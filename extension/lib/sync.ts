import { releaseTime } from './contest';
import { folderFor, LEETHUB_SLACK } from './format';
import type { GitHub } from './github';
import type { LeetCode } from './leetcode';
import { SyncError, type Config, type RepoEntry, type Solve, type State } from './types';

const BATCH = 10;
const PAUSE = 1000;
/** A submission still "judging" after this long is dead, so stop waiting for it. */
const PENDING_LIMIT = 10 * 60;

export interface Deps {
  leet: LeetCode;
  hub: GitHub;
  config: Config;
  state: State;
  holds: Record<string, number>;
  save: () => Promise<void>;
  saveConfig: () => Promise<void>;
  now: () => number;
  sleep: (ms: number) => Promise<void>;
}

/** Every count is of problems, not submissions: the repo keeps one solution per problem. */
export interface Counts {
  leetcode: number;
  github: number;
  /** Will be pushed on the next run. */
  waiting: number;
  /** Last solved before setup, and not imported yet. */
  older: number;
  held: number;
  failed: number;
}


export function isCurrent(r: RepoEntry | undefined, latest: { id: number; ts: number }): boolean {
  if (!r) return false;
  return r.id !== null ? r.id >= latest.id : latest.ts <= r.ts + LEETHUB_SLACK;
}

/** The newest accepted submission of every problem, by slug. */
export function latestBySlug(accepted: State['accepted']): Map<string, { id: number; ts: number; all: { id: number; ts: number }[] }> {
  const out = new Map<string, { id: number; ts: number; all: { id: number; ts: number }[] }>();
  for (const [key, a] of Object.entries(accepted)) {
    const id = Number(key);
    const cur = out.get(a.slug) ?? { id: 0, ts: 0, all: [] };
    cur.all.push({ id, ts: a.ts });
    if (id > cur.id) Object.assign(cur, { id, ts: a.ts });
    out.set(a.slug, cur);
  }
  return out;
}

/**
 * What still has to be pushed is always worked out from the two sides, never stored, so nothing can fall out of it.
 * The queue holds the latest accepted submission id of each problem the repo is behind on.
 */
export function sortOut(state: State, config: Pick<Config, 'importSince'>, holds: Record<string, number>, now: number) {
  const queue: number[] = [];
  const counts: Counts = { leetcode: 0, github: 0, waiting: 0, older: 0, held: 0, failed: 0 };
  let nextRelease = 0;
  let nextRetry = 0;
  const soonest = (a: number, b: number) => (a ? Math.min(a, b) : b);
  const latest = [...latestBySlug(state.accepted)].sort((a, b) => a[1].id - b[1].id);
  for (const [slug, l] of latest) {
    counts.leetcode++;
    if (isCurrent(state.repo[slug], l)) {
      counts.github++;
      continue;
    }
    if (l.ts < config.importSince) {
      counts.older++;
      continue;
    }
    const release = releaseTime(l.ts, slug, holds);
    if (release > now) {
      counts.held++;
      nextRelease = soonest(nextRelease, release);
      continue;
    }
    const failure = state.failures[l.id];
    if (failure) counts.failed++;
    else counts.waiting++;
    if (failure && failure.nextAt > now) nextRetry = soonest(nextRetry, failure.nextAt);
    else queue.push(l.id);
  }
  return { queue, counts, nextWake: nextRelease && nextRetry ? Math.min(nextRelease, nextRetry) : nextRelease || nextRetry };
}

const backoff = (tries: number) => [60, 300, 1800, 7200][Math.min(tries, 4) - 1]!;

/** Reads new history, newest first, until it meets something already read. */
async function scan(d: Deps): Promise<{ judging: boolean }> {
  const { state } = d;
  const cur = (state.scan ??= { offset: 0, maxId: 0, minPending: null });
  let judging = false;
  for (;;) {
    const page = await d.leet.history(cur.offset);
    for (const s of page.items) {
      cur.maxId = Math.max(cur.maxId, s.id);
      if (s.pending && d.now() - s.ts < PENDING_LIMIT) {
        judging = true;
        cur.minPending = Math.min(cur.minPending ?? s.id, s.id);
      } else if (s.accepted) {
        state.accepted[s.id] = { ts: s.ts, slug: s.slug, title: s.title };
      }
    }
    cur.offset += page.items.length;
    await d.save();
    const caughtUp = state.fullScanDone && page.items.some((s) => s.id <= state.scannedTo);
    if (!page.hasNext || !page.items.length || caughtUp) break;
    await d.sleep(PAUSE);
  }
  // Never mark a submission as read while it is still being judged.
  state.scannedTo = Math.max(state.scannedTo, cur.minPending === null ? cur.maxId : Math.min(cur.maxId, cur.minPending - 1));
  state.fullScanDone = true;
  state.scan = null;
  await d.save();
  return { judging };
}

/** One full pass. Returns when to run again (unix seconds), or 0 to wait for the normal schedule. */
export async function runSync(d: Deps): Promise<number> {
  const { state, config } = d;
  state.running = true;
  await d.save();
  try {
    const user = await d.leet.me();
    if (!user) throw new SyncError('leetcode-signin', 'Sign in to LeetCode in this browser. Nothing is lost: missed solves are picked up after that.');
    if (config.username && config.username !== user) {
      throw new SyncError('wrong-account', `This repo belongs to the LeetCode account "${config.username}", but you are signed in as "${user}".`);
    }
    if (!config.username) {
      config.username = user;
      await d.saveConfig();
    }

    const index = await d.hub.index(state.metaCache);
    state.repo = index.repo;
    state.metaCache = index.cache;
    await d.save();
    const { judging } = await scan(d);

    for (;;) {
      const { queue } = sortOut(state, config, d.holds, d.now());
      if (!queue.length) break;
      const solves: Solve[] = [];
      const bySlug = latestBySlug(state.accepted);
      for (const id of queue.slice(0, BATCH)) {
        try {
          const { slug } = state.accepted[id]!;
          state.questions[slug] ??= await d.leet.question(slug);
          const history = bySlug.get(slug)!.all.sort((a, b) => a.id - b.id);
          solves.push(await d.leet.solve(id, state.questions[slug]!, history));
          await d.sleep(PAUSE);
        } catch (e) {
          if (e instanceof SyncError) throw e;
          fail(d, id, (e as Error).message);
        }
      }
      if (solves.length) {
        const { pushed, failed, metas } = await d.hub.push(solves, config.timeZone);
        Object.assign(state.metaCache, metas);
        failed.forEach((f) => fail(d, f.id, f.message));
        for (const s of pushed) {
          state.repo[s.question.slug] = { folder: folderFor(s.question), id: s.id, ts: s.ts };
          delete state.failures[s.id];
          state.recent.unshift({
            id: s.id, number: s.question.id, title: s.question.title,
            difficulty: s.question.difficulty, folder: folderFor(s.question),
          });
        }
        state.recent.length = Math.min(state.recent.length, 5);
      }
      await d.save();
    }

    // A failure only matters while it is still the newest solve of a problem the repo is behind on.
    const latest = latestBySlug(state.accepted);
    for (const id of Object.keys(state.failures)) {
      const a = state.accepted[id];
      const l = a && latest.get(a.slug);
      if (!a || !l || l.id !== Number(id) || isCurrent(state.repo[a.slug], l)) delete state.failures[id];
    }
    state.error = null;
    state.lastOk = d.now();
    const { nextWake } = sortOut(state, config, d.holds, d.now());
    const recheck = judging ? d.now() + 30 : 0;
    return recheck && nextWake ? Math.min(recheck, nextWake) : recheck || nextWake;
  } catch (e) {
    const err = e instanceof SyncError ? e : new SyncError('other', (e as Error).message || 'Something went wrong. Will try again.');
    const tries = (state.error?.kind === err.kind ? state.error.tries : 0) + 1;
    const nextAt = Math.max(err.retryAt, d.now() + backoff(tries));
    state.error = { kind: err.kind, message: err.message, tries, nextAt };
    return nextAt;
  } finally {
    state.running = false;
    await d.save();
  }
}

function fail(d: Deps, id: number, message: string) {
  const tries = (d.state.failures[id]?.tries ?? 0) + 1;
  d.state.failures[id] = { tries, nextAt: d.now() + backoff(tries), message };
}

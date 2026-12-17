import type { ProblemMeta, Question, Solve } from './types';

const EXTENSIONS: Record<string, string> = {
  c: 'c', cpp: 'cpp', csharp: 'cs', java: 'java', kotlin: 'kt', scala: 'scala', swift: 'swift',
  python: 'py', python3: 'py', pythondata: 'py', javascript: 'js', typescript: 'ts', react: 'jsx', vanillajs: 'js',
  php: 'php', golang: 'go', ruby: 'rb', rust: 'rs', racket: 'rkt', erlang: 'erl', elixir: 'ex', dart: 'dart',
  mysql: 'sql', mssql: 'sql', oraclesql: 'sql', postgresql: 'sql', bash: 'sh',
};

/** Unknown languages still get saved. They only lose syntax highlighting. */
export const extensionFor = (lang: string) => EXTENSIONS[lang.toLowerCase()] ?? 'txt';

export const ROOT = 'leetcode';

/** LeetHub didn't record submission ids, so its solutions are matched by time. Its commit came right after the solve. */
export const LEETHUB_SLACK = 10 * 60;

/** The id git gives a file with this content, so a file we just wrote needn't be downloaded to be recognised. */
export async function gitBlobSha(content: string): Promise<string> {
  const body = new TextEncoder().encode(content);
  const head = new TextEncoder().encode(`blob ${body.length}\0`);
  const all = new Uint8Array(head.length + body.length);
  all.set(head);
  all.set(body, head.length);
  const hash = new Uint8Array(await crypto.subtle.digest('SHA-1', all));
  return [...hash].map((b) => b.toString(16).padStart(2, '0')).join('');
}

export const folderFor = (q: { id: number; slug: string }) => `${ROOT}/${String(q.id).padStart(4, '0')}-${q.slug}`;

export const solutionName = (lang: string) => `solution.${extensionFor(lang)}`;

/** "leetcode/0746-min-cost-climbing-stairs/meta.json" -> the folder, or null for any other file. */
export function metaFolder(path: string): string | null {
  const m = /^(leetcode\/\d+-[^/]+)\/meta\.json$/.exec(path);
  return m ? m[1]! : null;
}

/** "2026-12-15T02:10:38+05:45", so GitHub files the commit under the right local day. */
export function isoIn(ts: number, timeZone: string): string {
  const p = parts(ts, timeZone);
  const local = Date.UTC(+p.year!, +p.month! - 1, +p.day!, +p.hour!, +p.minute!, +p.second!) / 1000;
  const offset = Math.round((local - ts) / 60);
  const abs = Math.abs(offset);
  const two = (n: number) => String(n).padStart(2, '0');
  const zone = `${offset < 0 ? '-' : '+'}${two(Math.floor(abs / 60))}:${two(abs % 60)}`;
  return `${p.year}-${p.month}-${p.day}T${p.hour}:${p.minute}:${p.second}${zone}`;
}

function parts(ts: number, timeZone: string): Record<string, string> {
  const f = new Intl.DateTimeFormat('en-US', {
    timeZone, hourCycle: 'h23', year: 'numeric', month: '2-digit', day: '2-digit',
    hour: '2-digit', minute: '2-digit', second: '2-digit',
  });
  return Object.fromEntries(f.formatToParts(ts * 1000).map((p) => [p.type, p.value]));
}

const iso = (ts: number) => new Date(ts * 1000).toISOString().replace('.000Z', 'Z');

const beats = (n: number | null) => (n === null ? '' : ` (beats ${Math.round(n * 100) / 100}%)`);

export function commitMessage(s: Solve): string {
  const stats = [
    s.runtime && `Time ${s.runtime}${beats(s.runtimeBeats)}`,
    s.memory && `Memory ${s.memory}${beats(s.memoryBeats)}`,
  ].filter(Boolean);
  return `${s.question.id}. ${s.question.title} [${s.langName}]${stats.length ? `\n\n${stats.join(', ')}` : ''}`;
}

const round = (n: number | null) => (n === null ? null : Math.round(n * 100) / 100);

/** The new meta.json for a problem whose latest accepted solve is `s`. */
export function buildMeta(old: Partial<ProblemMeta> | null, s: Solve): ProblemMeta {
  const q = s.question;
  // Solves already listed (including LeetHub ones without an id) plus every one we know of.
  const byKey = new Map<string, { id: number | null; solvedAt: string }>();
  for (const x of old?.solves ?? []) {
    // A LeetHub entry has no id. It is the same solve as one we know that was judged just before it was committed.
    const at = Date.parse(x.solvedAt) / 1000;
    if (x.id === null && s.history.some((h) => h.ts <= at && at - h.ts <= LEETHUB_SLACK)) continue;
    byKey.set(x.id === null ? `t${x.solvedAt}` : `i${x.id}`, x);
  }
  for (const h of s.history) byKey.set(`i${h.id}`, { id: h.id, solvedAt: iso(h.ts) });
  const solves = [...byKey.values()].sort((a, b) => a.solvedAt.localeCompare(b.solvedAt) || (a.id ?? 0) - (b.id ?? 0));
  return {
    // Anything extra that was added to the file by hand is kept.
    ...old,
    schema: 1,
    number: q.id,
    slug: q.slug,
    title: q.title,
    url: `https://leetcode.com/problems/${q.slug}/`,
    difficulty: q.difficulty,
    topics: q.topics,
    acceptance: q.acceptance,
    file: solutionName(s.lang),
    latest: {
      id: s.id,
      solvedAt: iso(s.ts),
      lang: s.lang,
      langName: s.langName,
      runtime: s.runtime,
      runtimeMs: s.runtimeMs,
      runtimeBeats: round(s.runtimeBeats),
      memory: s.memory,
      memoryBytes: s.memoryBytes,
      memoryBeats: round(s.memoryBeats),
    },
    solves,
  };
}

/** A short README with the link. The problem statement belongs to LeetCode, so it isn't copied. */
export function readme(q: Question): string {
  const topics = q.topics.map((t) => t.name).join(', ');
  return `# ${q.id}. ${q.title}\n\n${q.difficulty}${topics ? ` · ${topics}` : ''}\n\n[Open on LeetCode](https://leetcode.com/problems/${q.slug}/)\n`;
}

/** Reads what sync needs back out of a meta.json. */
export function entryFromMeta(text: string): { slug: string; id: number | null; ts: number } | null {
  try {
    const m = JSON.parse(text);
    const at = Date.parse(m?.latest?.solvedAt);
    if (typeof m?.slug !== 'string' || Number.isNaN(at)) return null;
    return { slug: m.slug, id: typeof m.latest.id === 'number' ? m.latest.id : null, ts: Math.floor(at / 1000) };
  } catch {
    return null;
  }
}

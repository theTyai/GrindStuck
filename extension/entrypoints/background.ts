import { browser } from 'wxt/browser';
import { CONTEST_PAGE_HOLD, contestSlugFromUrl } from '../lib/contest';
import { GitHub } from '../lib/github';
import { LeetCode } from '../lib/leetcode';
import * as store from '../lib/store';
import { runSync, sortOut } from '../lib/sync';
import { emptyState } from '../lib/types';

const now = () => Math.floor(Date.now() / 1000);
const sleep = (ms: number) => new Promise<void>((r) => setTimeout(r, ms));
const web: typeof fetch = (...args) => fetch(...args);

export default defineBackground(() => {
  let current: Promise<void> | null = null;
  let again = false;
  let hint: ReturnType<typeof setTimeout> | undefined;

  /** Only one sync runs at a time. A request that arrives during one triggers another right after it. */
  function sync(): Promise<void> {
    if (current) {
      again = true;
      return current;
    }
    // Firefox stops an idle background page after about 30 seconds, and waiting on the
    // network does not count as busy. Any extension call does, so one runs every 20 seconds.
    const keepAlive = setInterval(() => void browser.runtime.getPlatformInfo(), 20_000);
    current = (async () => {
      do {
        again = false;
        try {
          await once();
        } catch (e) {
          await report(e);
        }
      } while (again);
    })().finally(() => {
      clearInterval(keepAlive);
      current = null;
    });
    return current;
  }

  /** Something broke outside the sync itself. It goes to the popup, never only to a console nobody reads. */
  async function report(e: unknown) {
    console.error('[GrindStuck]', e);
    const state = await store.loadState();
    const message = (e as Error)?.message || String(e);
    state.running = false;
    state.error = { kind: 'other', message: `Unexpected error: ${message}`, tries: (state.error?.tries ?? 0) + 1, nextAt: now() + 60, step: state.step || 'Starting the sync', at: now() };
    await store.saveState(state);
    await badge();
    await wakeAt(now() + 60);
  }

  async function once() {
    const config = await store.loadConfig();
    if (!config) return badge();
    const state = await store.loadState();
    if (state.error?.kind === 'rate' && state.error.nextAt > now()) {
      await wakeAt(state.error.nextAt);
      return badge();
    }
    // If the browser puts us to sleep halfway through, this brings us back.
    await browser.alarms.create('resume', { delayInMinutes: 1, periodInMinutes: 1 });
    await allowLeetCodeRequests();
    let lastStep = '';
    const next = await runSync({
      leet: new LeetCode(web, now),
      hub: new GitHub(web, now, config.repo, config.token),
      config,
      state,
      holds: await store.loadHolds(),
      save: async () => {
        if (state.step !== lastStep) console.info('[GrindStuck]', (lastStep = state.step));
        await store.saveState(state);
        await badge();
      },
      // Only the username is ours to write. The popup may have changed the rest meanwhile.
      saveConfig: async () => {
        const latest = await store.loadConfig();
        if (latest) await store.saveConfig({ ...latest, username: config.username });
      },
      now,
      sleep,
    });
    if (state.error) console.warn('[GrindStuck] stopped while:', state.error.step, '-', state.error.message);
    await browser.alarms.clear('resume');
    if (next) await wakeAt(next);
  }

  const wakeAt = (ts: number) => browser.alarms.create('wake', { when: Math.max(ts, now() + 5) * 1000 });

  async function badge() {
    const [config, state, holds] = await Promise.all([store.loadConfig(), store.loadState(), store.loadHolds()]);
    let text = '';
    if (!config || (state.error && state.error.kind !== 'network' && state.error.kind !== 'rate')) text = '!';
    else {
      const { counts } = sortOut(state, config, holds, now());
      const missing = counts.waiting + counts.failed;
      if (missing) text = String(missing);
    }
    await browser.action.setBadgeBackgroundColor({ color: text === '!' ? '#C9472F' : '#33475B' });
    await browser.action.setBadgeText({ text });
  }

  /** LeetCode only answers requests that come from its own site, so ours are labelled that way. */
  async function allowLeetCodeRequests() {
    const self = new URL(browser.runtime.getURL('/popup.html')).hostname;
    const set = (header: string, value: string) => ({ header, operation: 'set' as const, value });
    await browser.declarativeNetRequest.updateSessionRules({
      removeRuleIds: [1],
      addRules: [{
        id: 1,
        condition: { urlFilter: '|https://leetcode.com/graphql', initiatorDomains: [self], resourceTypes: ['xmlhttprequest'] },
        action: { type: 'modifyHeaders', requestHeaders: [set('origin', 'https://leetcode.com'), set('referer', 'https://leetcode.com/')] },
      }],
    });
  }

  // --- What starts a sync ---

  // 1. A submission, seen on the network. This works on every LeetCode page, and
  //    it is only a nudge: the real answer always comes from the history.
  browser.webRequest.onCompleted.addListener(
    (details) => {
      const judged = /\/submissions\/detail\/\d+\//.test(details.url);
      const submitted = /\/submit\/?(\?|$)/.test(details.url);
      if (!judged && !submitted) return;
      const contestSlug = contestSlugFromUrl(details.url);
      void (async () => {
        if (contestSlug) {
          const holds = await store.loadHolds();
          for (const [slug, until] of Object.entries(holds)) if (until < now()) delete holds[slug];
          holds[contestSlug] = now() + CONTEST_PAGE_HOLD;
          await store.saveHolds(holds);
        }
        await browser.alarms.create('hint', { delayInMinutes: 0.5 });
      })();
      clearTimeout(hint);
      hint = setTimeout(() => void sync(), 2500);
    },
    { urls: ['https://leetcode.com/*/submit*', 'https://leetcode.com/submissions/detail/*'] },
  );

  // 2. Every 30 minutes, plus any wake-up we asked for.
  browser.alarms.onAlarm.addListener((alarm) => {
    if (alarm.name === 'resume' && current) return; // still going, nothing to resume
    void sync();
  });

  // 3. The browser starting, or the extension being installed or updated.
  browser.runtime.onStartup.addListener(() => void start());
  browser.runtime.onInstalled.addListener(({ reason }) => {
    void start();
    if (reason === 'install') void browser.tabs.create({ url: browser.runtime.getURL('/setup.html') });
  });

  // 4. The buttons.
  browser.runtime.onMessage.addListener((message: store.Message) => {
    void (async () => {
      if (message.type === 'import') {
        const config = await store.loadConfig();
        if (config) await store.saveConfig({ ...config, importSince: 0 });
      }
      if (message.type === 'configured') {
        await current;
        const state = await store.loadState();
        await store.saveState({ ...emptyState(), accepted: {}, questions: state.questions });
      }
      if (message.type !== 'configured') {
        // Pressing a button retries failed solves straight away.
        if (!current) {
          const state = await store.loadState();
          for (const f of Object.values(state.failures)) f.nextAt = 0;
          await store.saveState(state);
        }
      }
      await start();
    })();
  });

  async function start() {
    await browser.alarms.create('regular', { delayInMinutes: 30, periodInMinutes: 30 });
    await sync();
  }
});

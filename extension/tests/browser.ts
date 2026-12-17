/** Runs the built extension in a real Chrome against the simulated LeetCode and GitHub. */
import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { mkdtempSync, readFileSync } from 'node:fs';
import { createServer } from 'node:https';
import { tmpdir } from 'node:os';
import { join, resolve } from 'node:path';
import { chromium, type Page } from 'playwright-core';
import { World } from './world';

const dir = mkdtempSync(join(tmpdir(), 'grindstuck-'));
const shots = process.env.SHOTS;
execFileSync('openssl', ['req', '-x509', '-newkey', 'rsa:2048', '-nodes', '-days', '2', '-subj', '/CN=localhost', '-keyout', join(dir, 'key'), '-out', join(dir, 'crt')], { stdio: 'ignore' });

const w = new World();
w.requireLeetCodeOrigin = true;
const now = () => Math.floor(Date.now() / 1000);
let nextId = 1000;
let offline = false;
const judging = new Map<number, number>();
const PAGE = `<!doctype html><title>LeetCode stand-in</title><script>
async function submit(slug, base = '/problems/') {
  const r = await fetch(base + slug + '/submit/', { method: 'POST' }); const { submission_id } = await r.json();
  for (;;) { const c = await (await fetch('/submissions/detail/' + submission_id + '/check/')).json(); if (c.state === 'SUCCESS') return submission_id; await new Promise(r => setTimeout(r, 300)); }
}</script>`;

const server = createServer({ key: readFileSync(join(dir, 'key')), cert: readFileSync(join(dir, 'crt')) }, (req, res) => {
  const chunks: Buffer[] = [];
  req.on('data', (c) => chunks.push(c)).on('end', () => {
    const url = `https://${req.headers.host!.replace(/:\d+$/, '')}${req.url}`;
    const cors = { 'access-control-allow-origin': '*', 'access-control-allow-headers': '*', 'access-control-allow-methods': '*' };
    const json = (body: unknown, status = 200, headers = {}) => { res.writeHead(status, { 'content-type': 'application/json', ...cors, ...headers }); res.end(JSON.stringify(body)); };
    if (req.method === 'OPTIONS') return json({});
    let m: RegExpExecArray | null;
    if ((m = /\/problems\/([^/]+)\/submit\/$/.exec(url))) {
      const id = nextId++;
      w.subs.push({ id, ts: now(), slug: m[1]!, status: 'Pending', pending: true });
      judging.set(id, Date.now() + 1200);
      setTimeout(() => Object.assign(w.subs.find((s) => s.id === id)!, { status: 'Accepted', pending: false }), 1200);
      return json({ submission_id: id });
    }
    if ((m = /\/submissions\/detail\/(\d+)\/check\/$/.exec(url))) return json({ state: Date.now() > judging.get(Number(m[1]))! ? 'SUCCESS' : 'PENDING' });
    if (offline) return void req.socket.destroy();
    if (url.startsWith('https://leetcode.com/') && req.method === 'GET') { res.writeHead(200, { 'content-type': 'text/html' }); return void res.end(PAGE); }
    const body = chunks.length ? JSON.parse(Buffer.concat(chunks).toString()) : undefined;
    const r = w.handle(req.method!, url, req.headers as Record<string, string>, body);
    json(r.body, r.status, r.headers);
  });
});
await new Promise<void>((r) => server.listen(0, '127.0.0.1', r));
const port = (server.address() as { port: number }).port;

const extension = resolve('build/chrome-mv3');
const ctx = await chromium.launchPersistentContext(join(dir, 'profile'), {
  executablePath: process.env.CHROME ?? '/usr/bin/google-chrome',
  headless: true,
  viewport: { width: 900, height: 1000 },
  ignoreHTTPSErrors: true,
  args: [`--disable-extensions-except=${extension}`, `--load-extension=${extension}`, '--no-proxy-server', '--ignore-certificate-errors', '--no-sandbox',
    `--host-resolver-rules=MAP leetcode.com:443 127.0.0.1:${port}, MAP api.github.com:443 127.0.0.1:${port}`],
});

async function until(what: string, ok: () => boolean | Promise<boolean>, seconds = 20) {
  const end = Date.now() + seconds * 1000;
  while (!(await ok())) {
    if (Date.now() > end) throw new Error(`Timed out: ${what}`);
    await new Promise((r) => setTimeout(r, 150));
  }
  console.log(`ok  ${what}`);
}
const arrived = (id: number) => () => Object.values(w.saved()).includes(id);
const savedCount = () => Object.keys(w.saved()).length;
const shot = async (p: Page, name: string, fullPage = true) => { if (shots) await p.screenshot({ path: join(shots, `${name}.png`), fullPage }); };

try {
  const worker = ctx.serviceWorkers()[0] ?? (await ctx.waitForEvent('serviceworker'));
  const base = worker.url().replace(/\/[^/]+$/, '');
  await until('setup page opens by itself after install', () => ctx.pages().some((p) => p.url().endsWith('/setup.html')));
  const setup = ctx.pages().find((p) => p.url().endsWith('/setup.html'))!;

  // Older history: 17 problems, most solved more than once. Only the latest of each is kept.
  for (let i = 1; i <= 40; i++) w.subs.push({ id: i, ts: now() - 86400 * (42 - i), slug: `problem-${(i % 17) + 1}`, status: i % 5 ? 'Accepted' : 'Wrong Answer', lang: i % 4 === 3 ? 'postgresql' : 'cpp' });
  const older = new Set(w.subs.filter((s) => s.status === 'Accepted').map((s) => s.slug)).size;

  await setup.fill('#repo', 'https://github.com/theTyai/GrindStuck.git');
  await setup.fill('#token', 'github_pat_wrong');
  await shot(setup, 'setup');
  await setup.click('form button');
  await until('a wrong token is explained', async () => /no longer accepts/.test((await setup.textContent('#problem')) ?? ''));
  await setup.fill('#token', w.token);
  await setup.selectOption('#zone', 'Asia/Katmandu');
  await setup.click('form button');
  await until('setup finds older solves without pushing them', async () => (await setup.textContent('#import')) === `Import ${older} older problems` && !savedCount());
  await shot(setup, 'setup-done');

  const popup = await ctx.newPage();
  await popup.setViewportSize({ width: 340, height: 560 });
  await popup.goto(`${base}/popup.html`);
  await shot(popup, 'popup-before', false);

  const page = await ctx.newPage();
  await page.goto('https://leetcode.com/problems/two-sum/');
  let id = nextId;
  void page.evaluate(`submit('two-sum')`).catch(() => {});
  await until('submission reached LeetCode', () => nextId > id);
  await page.close();
  await until('tab closed straight after Submit: still pushed', arrived(id), 45);

  const second = await ctx.newPage();
  await second.goto('https://leetcode.com/problems/two-sum/');
  await second.evaluate(`history.pushState({}, '', '/problems/house-robber/')`);
  id = nextId;
  await second.evaluate(`submit('house-robber')`);
  await until('next problem opened without a reload: pushed', arrived(id), 45);

  const contestId = nextId;
  await second.evaluate(`submit('valid-arrangement-of-pairs', '/contest/api/weekly-contest-999/problems/')`);
  await until('contest solve is held, and the popup says so', async () => /1 problem held until the contest ends/.test((await popup.textContent('#notes')) ?? ''), 45);
  assert(!arrived(contestId)());

  offline = true;
  id = nextId;
  await second.evaluate(`submit('min-cost-climbing-stairs')`);
  await until('offline: the popup explains', async () => /Can't reach/.test((await popup.textContent('#status')) ?? ''), 45);
  await shot(popup, 'popup-offline', false);
  offline = false;
  await popup.click('#sync');
  await until('back online: pushed', arrived(id), 30);

  await popup.click('#import');
  await until('import started', () => savedCount() >= 3 + 3, 40);
  await shot(popup, 'popup-importing', false);
  const cdp = await ctx.newCDPSession(popup);
  await cdp.send('ServiceWorker.enable');
  await cdp.send('ServiceWorker.stopAllWorkers');
  const frozen = savedCount();
  await until('extension killed mid-import: finishes on its own', () => savedCount() === older + 3, 140);
  assert(frozen < older + 3);

  assert.equal(w.history().length - 1, older + 3, 'one commit per problem, none doubled');
  console.log('ok  one commit per problem, none doubled');
  await until('popup counts problems on both sides', async () => (await popup.textContent('#lc')) === String(older + 4) && (await popup.textContent('#gh')) === String(older + 3) && !(await popup.isDisabled('#sync')));
  await shot(popup, 'popup-done', false);
  await popup.emulateMedia({ colorScheme: 'dark' });
  await shot(popup, 'popup-dark', false);
  console.log('All browser checks passed.');
} catch (e) {
  const p = ctx.pages().find((x) => x.url().endsWith('/popup.html'));
  console.log('state when it failed:', await p?.evaluate(async () => { const c = (globalThis as any).chrome; const { state } = await c.storage.local.get('state'); return JSON.stringify({ ...state, accepted: Object.keys(state.accepted).length, questions: 0, alarms: await c.alarms.getAll(), now: Date.now() }); }).catch(String), savedCount(), w.log.slice(-6));
  throw e;
} finally {
  await ctx.close();
  server.close();
}

import { browser } from 'wxt/browser';
import { loadConfig, loadHolds, loadState, type Message } from '../../lib/store';
import { sortOut } from '../../lib/sync';

const $ = <T extends HTMLElement>(id: string) => document.getElementById(id) as T;
const send = (m: Message) => void browser.runtime.sendMessage(m).catch(() => {});
const problems = (n: number) => `${n} ${n === 1 ? 'problem' : 'problems'}`;

async function draw() {
  const [config, state, holds] = await Promise.all([loadConfig(), loadState(), loadHolds()]);
  const status = $('status');
  if (!config) {
    status.textContent = 'Connect your GitHub repo to start.';
    $('sync').textContent = 'Set up';
    $('sync').className = 'main';
    return;
  }
  const { counts: c } = sortOut(state, config, holds, Date.now() / 1000);
  const known = state.fullScanDone || c.leetcode > 0;
  $('lc').textContent = known ? String(c.leetcode) : '–';
  $('gh').textContent = known ? String(c.github) : '–';
  $('bar').firstElementChild!.setAttribute('style', `width:${c.leetcode ? (c.github / c.leetcode) * 100 : 0}%`);

  const missing = c.waiting + c.failed;
  status.className = state.error && !state.running ? 'bad' : '';
  status.textContent = state.running
    ? !state.fullScanDone ? 'Reading your LeetCode history…' : missing ? `Pushing ${problems(missing)}…` : 'Checking for new solves…'
    : state.error ? state.error.message
    : !state.lastOk ? 'Starting…'
    : missing ? `${problems(missing)} still to push.`
    : c.older || c.held ? 'Everything new is on GitHub.'
    : c.leetcode ? 'Your latest solution to every problem is on GitHub.' : 'No accepted solves on this account yet.';

  const failures = Object.entries(state.failures);
  const notes = [
    ...(c.held ? [`${problems(c.held)} held until the contest ends.`] : []),
    ...failures.slice(0, 3).map(([id, f]) => `${state.accepted[id]?.title ?? id}: ${f.message}. Will retry.`),
  ];
  $('notes').replaceChildren(...notes.map((t) => Object.assign(document.createElement('li'), { textContent: t })));

  $('import').hidden = !c.older || state.running;
  $('import').textContent = `Import ${c.older} older`;
  const sync = $<HTMLButtonElement>('sync');
  sync.className = '';
  sync.textContent = state.running ? 'Syncing…' : 'Sync now';
  sync.disabled = state.running;

  const url = `https://github.com/${config.repo}`;
  $<HTMLAnchorElement>('repo').href = url;
  $('repo').hidden = false;
  $('recent').hidden = !state.recent.length;
  $('recent').querySelector('ol')!.replaceChildren(...state.recent.map((r) => {
    const a = Object.assign(document.createElement('a'), { href: `${url}/tree/HEAD/${r.folder}`, target: '_blank' });
    const mark = document.createElement('i');
    mark.className = r.difficulty;
    mark.title = r.difficulty;
    const n = Object.assign(document.createElement('span'), { className: 'n', textContent: String(r.number) });
    const t = Object.assign(document.createElement('span'), { className: 't', textContent: r.title });
    a.append(mark, n, t);
    const li = document.createElement('li');
    li.append(a);
    return li;
  }));
}

$('sync').onclick = async () => {
  if (await loadConfig()) send({ type: 'sync' });
  else void browser.tabs.create({ url: browser.runtime.getURL('/setup.html') });
};
$('import').onclick = () => send({ type: 'import' });
browser.storage.onChanged.addListener(() => void draw());
void draw();

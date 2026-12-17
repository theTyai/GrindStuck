import { browser } from 'wxt/browser';
import { GitHub } from '../../lib/github';
import { loadConfig, loadHolds, loadState, saveConfig, type Message } from '../../lib/store';
import { sortOut } from '../../lib/sync';

const $ = <T extends HTMLElement>(id: string) => document.getElementById(id) as T;
const send = (m: Message) => void browser.runtime.sendMessage(m).catch(() => {});
const now = () => Math.floor(Date.now() / 1000);

const make = new URL('https://github.com/settings/personal-access-tokens/new');
make.search = new URLSearchParams({
  name: 'GrindStuck Sync', description: 'Pushes my LeetCode solutions', contents: 'write', expires_in: '365',
}).toString();
$<HTMLAnchorElement>('make').href = make.href;

const here = Intl.DateTimeFormat().resolvedOptions().timeZone;
const zones = [...new Set([here, ...Intl.supportedValuesOf('timeZone')])].sort();
$('zone').append(...zones.map((z) => new Option(z.replaceAll('_', ' '), z, z === here, z === here)));

const form = document.querySelector('form')!;
const button = form.querySelector('button')!;
const fields = { repo: $<HTMLInputElement>('repo'), token: $<HTMLInputElement>('token'), zone: $<HTMLSelectElement>('zone') };

const saved = await loadConfig();
if (saved) {
  fields.repo.value = saved.repo;
  fields.zone.value = saved.timeZone;
  fields.token.placeholder = 'Saved. Paste a new one only to replace it.';
  button.textContent = 'Save';
}

form.onsubmit = async (event) => {
  event.preventDefault();
  // Firefox lets people switch site access off. The sync needs both sites, so ask now, while
  // the click still counts. It returns at once without asking when access is already there.
  const access = browser.permissions.request({ origins: ['https://leetcode.com/*', 'https://api.github.com/*'] }).catch(() => false);
  const problem = $('problem');
  problem.textContent = '';
  const repo = fields.repo.value.trim().replace(/^(https?:\/\/)?(www\.)?github\.com\//, '').replace(/(\.git)?\/*$/, '');
  const before = await loadConfig();
  const token = fields.token.value.trim() || before?.token || '';
  if (!/^[\w.-]+\/[\w.-]+$/.test(repo)) return stop('Write the repo as owner/name, for example your-name/leetcode.', fields.repo);
  if (!token) return stop('Paste the token you created on GitHub.', fields.token);

  if (!(await access)) {
    return stop('GrindStuck Sync needs access to leetcode.com and api.github.com to read your solves and push them.');
  }

  button.disabled = true;
  const label = button.textContent;
  button.textContent = 'Checking…';
  try {
    await new GitHub((...a) => fetch(...a), now, repo, token).checkWrite();
    const same = before?.repo === repo;
    await saveConfig({
      repo, token, timeZone: fields.zone.value,
      importSince: same ? before.importSince : now(),
      ...(same && before.username ? { username: before.username } : {}),
    });
    fields.token.value = '';
    $('done').hidden = false;
    $('found').textContent = 'Reading your LeetCode history…';
    send({ type: 'configured' });
    $('done').scrollIntoView({ behavior: 'smooth' });
  } catch (e) {
    stop((e as Error).message);
  } finally {
    button.disabled = false;
    button.textContent = label;
  }

  function stop(message: string, field?: HTMLElement) {
    problem.textContent = message;
    field?.focus();
  }
};

$('import').onclick = () => send({ type: 'import' });

browser.storage.onChanged.addListener(async () => {
  if ($('done').hidden) return;
  const [config, state, holds] = await Promise.all([loadConfig(), loadState(), loadHolds()]);
  if (!config) return;
  const { counts: c } = sortOut(state, config, holds, now());
  $('import').hidden = !c.older || !state.fullScanDone || state.running;
  $('import').textContent = `Import ${c.older} older ${c.older === 1 ? 'problem' : 'problems'}`;
  $('found').textContent = state.error && !state.running ? state.error.message
    : !state.fullScanDone ? `Reading your LeetCode history… ${c.leetcode} problems solved so far`
    : c.waiting ? `Pushing to GitHub: ${c.github} of ${c.leetcode} problems done. You can close this page.`
    : `${c.leetcode} problems solved on LeetCode, ${c.github} up to date on GitHub.`;
});

/**
 * Reads ../leetcode/<number>-<slug>/{meta.json, solution.*} and writes the site's data:
 *   public/data/index.json            every problem, without code
 *   public/data/problems/<n>.json      code, highlighted with Shiki
 * Solve days are counted in SITE_TIME_ZONE (default Asia/Kolkata).
 * If a meta.json has no solve times, the folder's git commit dates are used.
 */
import { execFileSync } from 'node:child_process';
import { existsSync, mkdirSync, readdirSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import { dirname, join, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import { createHighlighter } from 'shiki';

const here = dirname(fileURLToPath(import.meta.url));
const ROOT = resolve(here, '../..');
const SOURCE = join(ROOT, 'leetcode');
const OUT = resolve(here, '../public/data');
const TIME_ZONE = process.env.SITE_TIME_ZONE || 'Asia/Kolkata';
const BARS = 16;

const LANGS = {
  cpp: 'cpp', c: 'c', cs: 'csharp', java: 'java', kt: 'kotlin', scala: 'scala', swift: 'swift', py: 'python',
  js: 'javascript', jsx: 'jsx', ts: 'typescript', php: 'php', go: 'go', rb: 'ruby', rs: 'rust', rkt: 'racket',
  erl: 'erlang', ex: 'elixir', dart: 'dart', sql: 'sql', sh: 'bash', txt: 'text',
};
/** Languages where blocks are shown by indentation rather than braces. */
const INDENTED = new Set(['py', 'rb', 'sql', 'ex', 'txt', 'sh', 'rkt', 'erl']);

const dayIn = (iso) => {
  const p = Object.fromEntries(new Intl.DateTimeFormat('en-US', { timeZone: TIME_ZONE, year: 'numeric', month: '2-digit', day: '2-digit' })
    .formatToParts(new Date(iso)).map((x) => [x.type, x.value]));
  return `${p.year}-${p.month}-${p.day}`;
};

function gitDates(folder) {
  try {
    return execFileSync('git', ['log', '--format=%aI', '--', folder], { cwd: ROOT }).toString().split('\n').filter(Boolean);
  } catch {
    return [];
  }
}

function repoName() {
  if (process.env.GITHUB_REPOSITORY) return process.env.GITHUB_REPOSITORY;
  try {
    const url = execFileSync('git', ['remote', 'get-url', 'origin'], { cwd: ROOT }).toString().trim();
    return /github\.com[:/]([^/]+\/[^/.]+)/.exec(url)?.[1] ?? null;
  } catch {
    return null;
  }
}

/** Nesting depth at the start of each line: braces for C-like languages, indentation for the rest. */
function depths(code, ext) {
  const lines = code.replace(/\s+$/, '').split('\n');
  if (INDENTED.has(ext)) {
    const widths = lines.filter((l) => l.trim()).map((l) => l.replace(/\t/g, '    ').match(/^ */)[0].length);
    const unit = Math.max(2, Math.min(4, ...widths.filter((w) => w > 0)));
    return lines.map((l) => (l.trim() ? Math.floor(l.replace(/\t/g, '    ').match(/^ */)[0].length / unit) : -1));
  }
  let depth = 0;
  let block = false;
  return lines.map((line) => {
    if (!line.trim()) return -1;
    const startsClosed = /^\s*[}\])]/.test(line);
    const at = Math.max(0, depth - (startsClosed ? 1 : 0));
    // Rough tokenizer: skip strings, chars and comments.
    for (let i = 0; i < line.length; i++) {
      const c = line[i];
      if (block) { if (c === '*' && line[i + 1] === '/') { block = false; i++; } continue; }
      if (c === '/' && line[i + 1] === '/') break;
      if (c === '/' && line[i + 1] === '*') { block = true; i++; continue; }
      if (c === '"' || c === "'" || c === '`') { const q = c; i++; while (i < line.length && line[i] !== q) { if (line[i] === '\\') i++; i++; } continue; }
      if (c === '{') depth++;
      if (c === '}') depth = Math.max(0, depth - 1);
    }
    return at;
  });
}

/** BARS values: the deepest line in each slice of the code, so long and short solutions draw the same width. */
function profile(d) {
  const lines = d.filter((x) => x >= 0);
  if (!lines.length) return [];
  const n = Math.min(BARS, lines.length);
  return Array.from({ length: n }, (_, i) => Math.max(...lines.slice(Math.floor((i * lines.length) / n), Math.floor(((i + 1) * lines.length) / n))));
}

const folders = existsSync(SOURCE) ? readdirSync(SOURCE).filter((f) => existsSync(join(SOURCE, f, 'meta.json'))) : [];
const highlighter = await createHighlighter({ themes: ['min-light', 'min-dark'], langs: [...new Set(Object.values(LANGS).filter((l) => l !== 'text'))] });

rmSync(OUT, { recursive: true, force: true });
mkdirSync(join(OUT, 'problems'), { recursive: true });

const problems = [];
for (const folder of folders.sort()) {
  const dir = join(SOURCE, folder);
  let meta;
  try {
    meta = JSON.parse(readFileSync(join(dir, 'meta.json'), 'utf8'));
  } catch {
    console.warn(`skipped ${folder}: meta.json is not valid JSON`);
    continue;
  }
  const file = meta.file && existsSync(join(dir, meta.file)) ? meta.file : readdirSync(dir).find((f) => f.startsWith('solution.'));
  if (!file) {
    console.warn(`skipped ${folder}: no solution file`);
    continue;
  }
  const ext = file.split('.').pop();
  const code = readFileSync(join(dir, file), 'utf8').replace(/\r\n/g, '\n');
  const number = Number(meta.number ?? meta.id ?? folder.split('-')[0]);
  const latest = meta.latest ?? {};

  let times = (meta.solves ?? []).map((s) => s.solvedAt).filter(Boolean);
  if (!times.length && latest.solvedAt) times = [latest.solvedAt];
  if (!times.length) times = gitDates(`leetcode/${folder}`);
  times.sort();
  const lineDepths = depths(code, ext);

  problems.push({
    number,
    slug: meta.slug ?? folder.replace(/^\d+-/, ''),
    title: meta.title ?? folder,
    url: meta.url ?? `https://leetcode.com/problems/${meta.slug}/`,
    difficulty: meta.difficulty ?? 'Unknown',
    topics: (meta.topics ?? []).map((t) => t.name ?? t),
    acceptance: meta.acceptance ?? null,
    folder: `leetcode/${folder}`,
    file,
    lang: ext,
    langName: latest.langName ?? ext,
    runtime: latest.runtime ?? null,
    runtimeBeats: latest.runtimeBeats ?? null,
    memory: latest.memory ?? null,
    memoryBeats: latest.memoryBeats ?? null,
    solvedAt: times.at(-1) ?? null,
    days: [...new Set(times.map(dayIn))],
    lines: lineDepths.filter((d) => d >= 0).length,
    maxDepth: Math.max(0, ...lineDepths),
    depth: profile(lineDepths),
  });

  const html = highlighter.codeToHtml(code.replace(/\s+$/, ''), {
    lang: LANGS[ext] ?? 'text',
    themes: { light: 'min-light', dark: 'min-dark' },
    defaultColor: false,
  });
  writeFileSync(join(OUT, 'problems', `${number}.json`), JSON.stringify({ number, code, html, depths: lineDepths }));
}

const index = {
  timeZone: TIME_ZONE,
  today: dayIn(new Date().toISOString()),
  generatedAt: new Date().toISOString(),
  repo: repoName(),
  problems: problems.sort((a, b) => (b.solvedAt ?? '').localeCompare(a.solvedAt ?? '') || a.number - b.number),
};
writeFileSync(join(OUT, 'index.json'), JSON.stringify(index));
console.log(`site data: ${problems.length} problems, ${new Set(problems.flatMap((p) => p.days)).size} days, time zone ${TIME_ZONE}`);

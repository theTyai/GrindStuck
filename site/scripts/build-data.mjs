/**
 * Reads ../leetcode/<number>-<slug>/meta.json and writes the site's data to
 * public/data/index.json: every problem with the days it was solved on.
 * Solve days are counted in SITE_TIME_ZONE (default Asia/Kolkata).
 * If a meta.json has no solve times, the folder's git commit dates are used.
 */
import { execFileSync } from 'node:child_process';
import { existsSync, mkdirSync, readdirSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import { dirname, join, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';

const here = dirname(fileURLToPath(import.meta.url));
const ROOT = resolve(here, '../..');
const SOURCE = join(ROOT, 'leetcode');
const OUT = resolve(here, '../public/data');
const TIME_ZONE = process.env.SITE_TIME_ZONE || 'Asia/Kolkata';

const dayIn = (iso) => {
  const p = Object.fromEntries(new Intl.DateTimeFormat('en-US', { timeZone: TIME_ZONE, year: 'numeric', month: '2-digit', day: '2-digit' })
    .formatToParts(new Date(iso)).map((x) => [x.type, x.value]));
  return `${p.year}-${p.month}-${p.day}`;
};

function gitDates(folder) {
  try {
    return execFileSync('git', ['log', '--format=%aI', '--', folder], { cwd: ROOT, stdio: ['ignore', 'pipe', 'ignore'] }).toString().split('\n').filter(Boolean);
  } catch {
    return [];
  }
}

/**
 * owner/name for links to GitHub. SITE_REPO overrides it; on GitHub Actions and Vercel it
 * comes from the build's own variables; otherwise from the git remote.
 */
function repoName() {
  const env = process.env;
  if (env.SITE_REPO) return env.SITE_REPO;
  if (env.GITHUB_REPOSITORY) return env.GITHUB_REPOSITORY;
  if (env.VERCEL_GIT_PROVIDER === 'github' && env.VERCEL_GIT_REPO_OWNER && env.VERCEL_GIT_REPO_SLUG) return `${env.VERCEL_GIT_REPO_OWNER}/${env.VERCEL_GIT_REPO_SLUG}`;
  try {
    const url = execFileSync('git', ['remote', 'get-url', 'origin'], { cwd: ROOT, stdio: ['ignore', 'pipe', 'ignore'] }).toString().trim();
    return /github\.com[:/]([^/]+\/[^/.]+)/.exec(url)?.[1] ?? null;
  } catch {
    return null;
  }
}

/** The branch solution links point at. SITE_BRANCH overrides it. */
function branchName() {
  if (process.env.SITE_BRANCH) return process.env.SITE_BRANCH;
  if (process.env.GITHUB_REF_NAME && process.env.GITHUB_REF_TYPE === 'branch') return process.env.GITHUB_REF_NAME;
  if (process.env.VERCEL_GIT_COMMIT_REF) return process.env.VERCEL_GIT_COMMIT_REF;
  try {
    return execFileSync('git', ['symbolic-ref', '--short', 'refs/remotes/origin/HEAD'], { cwd: ROOT, stdio: ['ignore', 'pipe', 'ignore'] }).toString().trim().replace(/^origin\//, '') || 'main';
  } catch {
    return 'main';
  }
}

if (!existsSync(SOURCE)) {
  // On Vercel this means "Include files outside of the Root Directory in the Build Step" is off.
  console.error(`site data: ${SOURCE} not found. The site is built from ../leetcode, so the build needs the whole repository.`);
  process.exit(1);
}
const folders = existsSync(SOURCE) ? readdirSync(SOURCE).filter((f) => existsSync(join(SOURCE, f, 'meta.json'))) : [];

rmSync(OUT, { recursive: true, force: true });
mkdirSync(OUT, { recursive: true });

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
  const number = Number(meta.number ?? meta.id ?? folder.split('-')[0]);
  const latest = meta.latest ?? {};

  let times = (meta.solves ?? []).map((s) => s.solvedAt).filter(Boolean);
  if (!times.length && latest.solvedAt) times = [latest.solvedAt];
  if (!times.length) times = gitDates(`leetcode/${folder}`);
  times.sort();

  problems.push({
    number,
    slug: meta.slug ?? folder.replace(/^\d+-/, ''),
    title: meta.title ?? folder,
    url: meta.url ?? `https://leetcode.com/problems/${meta.slug}/`,
    difficulty: meta.difficulty ?? 'Unknown',
    topics: (meta.topics ?? []).map((t) => t.name ?? t),
    folder: `leetcode/${folder}`,
    file,
    lang: ext,
    langName: latest.langName ?? ext,
    solvedAt: times.at(-1) ?? null,
    days: [...new Set(times.map(dayIn))],
  });
}

const index = {
  timeZone: TIME_ZONE,
  today: dayIn(new Date().toISOString()),
  repo: repoName(),
  branch: branchName(),
  problems: problems.sort((a, b) => (b.solvedAt ?? '').localeCompare(a.solvedAt ?? '') || a.number - b.number),
};
writeFileSync(join(OUT, 'index.json'), JSON.stringify(index));
console.log(`site data: ${problems.length} problems, ${new Set(problems.flatMap((p) => p.days)).size} days, time zone ${TIME_ZONE}`);

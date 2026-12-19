# GrindStuck

Every LeetCode problem you solve, kept in your own GitHub repo and shown on a site of its own.

- **GrindStuck Sync**, a browser extension, pushes your latest accepted solution to each problem into `leetcode/` in a GitHub repo you choose. Each problem gets its own folder.
- **The site** reads that folder and shows it on a black page:
  - solved counts by difficulty;
  - a month-by-month activity heatmap; click a day to see what you solved;
  - milestones and streaks;
  - your most practised topics;
  - difficulty trends;
  - a Topics tab that groups every problem by technique.

Live example: https://grind-stuck.vercel.app

## What's in the repo

```
leetcode/     your solutions, one folder per problem (written by the extension)
extension/    GrindStuck Sync, the browser extension (Chrome, Edge, Brave, Firefox)
site/         the site, built from leetcode/ (React + Vite)
```

Each problem folder:

```
leetcode/0746-min-cost-climbing-stairs/
  solution.cpp   your latest accepted solution (replaced when you solve it again, in any language)
  meta.json      number, title, difficulty, topics, language, runtime, memory, every solve time
  README.md      title and link to the problem (written once, yours to edit)
```

## Pick your use case

| You want | Do |
|---|---|
| Your solutions backed up to GitHub | Steps 1 and 2 |
| Backup plus the site | Steps 1, 2 and 3 |
| Only the site, for a repo that already has `leetcode/<number>-<slug>/meta.json` folders | Step 3 |

### 1. Make your own repo

Use one of these:

- **Fork or copy this repo**, then delete everything inside `leetcode/` so you start empty. Keep `extension/` and `site/`.
- **Start an empty repo** if you only want the backup. The extension creates `leetcode/` itself.

The repo can be public or private. For a private repo, the site's Solution links only open for you.

### 2. Install the extension and connect it

**Install it from source:**

```
cd extension
npm ci
npm run build
```

- **Chrome, Edge or Brave:** open `chrome://extensions` (or `edge://extensions`), turn on Developer mode, click **Load unpacked** and choose `extension/build/chrome-mv3`.
- **Firefox:** open `about:debugging#/runtime/this-firefox`, click **Load Temporary Add-on** and choose `extension/build/firefox-mv3/manifest.json`. A temporary add-on is removed when Firefox closes.

**Create a GitHub token** at GitHub → Settings → Developer settings → Fine-grained tokens:

- Repository access: **only the one repo**.
- Permissions: **Contents: Read and write**. Nothing else.

**Connect.** The setup page opens after install. You can open it again later from **Settings** in the extension's popup. Enter:

- the repo as `owner/name`;
- the token;
- your time zone (used for the dates on the commits; the site counts LeetCode days, see below).

**Stay signed in to leetcode.com** in the same browser. The extension reads your submissions from there.

**How it behaves:**

- **First import.** Only solves made after setup are pushed until you press **Import** on the setup page. Import backfills your whole history: the latest accepted solution per problem, about 50 problems per commit.
- **Ongoing sync.** After each accepted submission, every 30 minutes and when the browser starts, it compares LeetCode with the repo and pushes what's missing. A solve it misses is picked up on the next run.
- **Contests.** Solves made during LeetCode's weekly and biweekly contests wait until the contest is over.
- **Popup.** It shows problems solved on LeetCode versus up to date on GitHub, what it's doing now, and the last error with the step it failed at.

### 3. Put the site online

The site is rebuilt from `leetcode/` every time you push, so new solves appear after the next deploy.

**Vercel (easiest):**

1. Import the repo at vercel.com.
2. Set **Root Directory** to `site`. `site/vercel.json` sets the framework, build command and output.
3. Leave **Include files outside of the Root Directory in the Build Step** on. It's on by default, and the build needs it to read `../leetcode`.
4. No environment variables are needed. Don't set `BASE_PATH`.

**GitHub Pages:**

1. In the repo's Settings → Pages, set Source to **GitHub Actions**.
2. Add `.github/workflows/site.yml`:

```yaml
name: Site
on: { push: { branches: [main] }, workflow_dispatch: {} }
permissions: { contents: read, pages: write, id-token: write }
jobs:
  build:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v4
        with: { fetch-depth: 0 }
      - uses: actions/setup-node@v4
        with: { node-version: 24 }
      - run: npm ci && npm run build
        working-directory: site
        env:
          BASE_PATH: /${{ github.event.repository.name }}/   # Pages serves the site at /<repo>/
      - uses: actions/upload-pages-artifact@v3
        with: { path: site/dist }
  deploy:
    needs: build
    runs-on: ubuntu-latest
    environment: { name: github-pages, url: '${{ steps.d.outputs.page_url }}' }
    steps:
      - { id: d, uses: actions/deploy-pages@v4 }
```

**Run it on your computer:**

```
cd site
npm ci
npm run dev
```

**Which day a solve counts for.** The site uses LeetCode's day, which starts at 00:00 UTC (5:30 AM in India, 5:45 AM in Nepal). A solve at 3 AM in India counts for the day before, as it does on LeetCode. Set `SITE_TIME_ZONE` (for example `Asia/Kolkata`) to switch at midnight in your own zone instead.

**Build settings.** All of them are optional environment variables:

| Variable | Default | What it does |
|---|---|---|
| `SITE_TIME_ZONE` | `UTC` (the LeetCode day) | Time zone used to decide which day a solve counts for |
| `SITE_REPO` | from Vercel, GitHub Actions or the git remote | `owner/name` the Solution links point at |
| `SITE_BRANCH` | the deployed branch, else `main` | Branch the Solution links point at |
| `BASE_PATH` | `/` | Path the site is served under; `/<repo>/` on GitHub Pages |

## meta.json

The extension writes more fields (runtime and memory percentiles, acceptance) than the site reads. Any fields you add yourself are kept.

```json
{
  "number": 746,
  "slug": "min-cost-climbing-stairs",
  "title": "Min Cost Climbing Stairs",
  "url": "https://leetcode.com/problems/min-cost-climbing-stairs/",
  "difficulty": "Easy",
  "topics": [{ "name": "Array", "slug": "array" }, { "name": "Dynamic Programming", "slug": "dynamic-programming" }],
  "file": "solution.cpp",
  "solves": [{ "id": 1234567890, "solvedAt": "2026-05-31T14:02:11Z" }],
  "latest": { "id": 1234567890, "solvedAt": "2026-05-31T14:02:11Z", "langName": "C++", "runtime": "0 ms", "memory": "17.7 MB" }
}
```

Topics may also be plain strings (`"topics": ["Array"]`). If a folder has no solve times, the site uses the folder's git commit dates instead.

## Development

| Where | Command | What it does |
|---|---|---|
| `extension/` | `npm run dev` / `npm run dev:firefox` | Opens a browser with the extension and live reload |
| `extension/` | `npm test` | Tests the sync engine against a simulated LeetCode and GitHub |
| `extension/` | `npm run check` | Type check |
| `extension/` | `npm run zip:all` | Store packages in `extension/build/` (Chrome/Edge, Firefox, and a sources zip) |
| `site/` | `npm test` | Tests which day a solve counts for |
| `site/` | `npm run build` | Reads `../leetcode`, type checks, builds `site/dist` |

To publish the extension to a store, use [extension/STORE_LISTING.md](extension/STORE_LISTING.md) for the listing text and [extension/PRIVACY.md](extension/PRIVACY.md) for the privacy policy. More on how the extension works: [extension/README.md](extension/README.md).

## Troubleshooting

- **Site is blank, and the console shows 404s for `/<repo>/assets/...`:**
  - On Vercel, `BASE_PATH` must not be set.
  - On GitHub Pages, it must be `/<repo>/`.
- **Vercel build fails with "leetcode not found":** turn on *Include files outside of the Root Directory in the Build Step*.
- **New solves aren't on the site:** the site only changes when it is rebuilt. Push, or redeploy.
- **Problems are missing from GitHub:**
  - Press Import on the setup page once to backfill older solves.
  - Make sure you're signed in to leetcode.com in that browser.
  - Open the popup to see the last error and the step it failed at.
- **Firefox sync stops partway:** Firefox pauses idle extensions. The sync keeps itself awake and resumes where it stopped, so open the popup or wait for the next run. Problems already fetched aren't fetched again.
- **Wrong day on the heatmap:** days start at 00:00 UTC, like on LeetCode, so a solve in the early morning in Asia shows on the day before. Check that `SITE_TIME_ZONE` isn't set, or set it to your own zone if you prefer local days.

## License

[MIT](LICENSE). The extension and the site are free to use, change and share. Solutions in `leetcode/` are your own; problem titles and links belong to LeetCode.

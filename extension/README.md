# GrindStuck Sync

A browser extension that keeps your latest accepted LeetCode solution to every problem in a GitHub repo you choose, and shows when one is missing. Part of [GrindStuck](../README.md).

It doesn't watch the Submit button. It compares your LeetCode history with the repo and pushes the difference. That runs after each submission, every 30 minutes, and when the browser starts, so a missed solve is always picked up later.

## What it writes

```
leetcode/0746-min-cost-climbing-stairs/
  solution.cpp   your latest accepted solution (replaced when you solve it again, in any language)
  meta.json      number, title, difficulty, topics, language, runtime, memory, percentiles, every solve time
  README.md      title and a link to the problem (written once, yours to edit)
```

Each update is one commit, dated when you solved it. Extra fields you add to `meta.json` are kept. A folder you delete is pushed again on the next sync. A problem saved under the wrong number is moved to the right one.

Languages map to extensions (`cpp`, `py`, `java`, `sql` for every SQL dialect including PostgreSQL, …). A language it doesn't know is saved as `.txt`.

## Build from source

Needs Node.js 20 or newer and npm.

```
npm ci
npm run build:firefox   # writes build/firefox-mv3 (the same files as the Firefox package)
npm run build:chrome    # writes build/chrome-mv3
```

Setting up the token and the first import are covered in the [main README](../README.md#2-install-the-extension-and-connect-it).

## Good to know

- **Counters:** the popup counts problems, not submissions: solved on LeetCode, and up to date on GitHub.
- **Older solves:** only problems solved after setup are pushed until you press Import. Import also keeps only the latest solution per problem.
- **Contests:** solves made during LeetCode's weekly and biweekly slots, or sent from a contest page, wait until the contest is over.
- **Token:** stored only in this browser and sent only to GitHub. It needs `Contents: Read and write` on the one repo.
- **LeetHub folders:** folders whose `meta.json` has `"id": null` (imported from LeetHub) count as up to date until you solve the problem again.
- **If LeetCode changes its site:** every LeetCode call is in `lib/leetcode.ts`.

## Develop

| Command | What it does |
|---|---|
| `npm run dev` / `npm run dev:firefox` | Opens a browser with the extension and live reload |
| `npm run build` | Builds `build/chrome-mv3` and `build/firefox-mv3` |
| `npm run zip:all` | Store packages in `build/`: Chrome/Edge zip, Firefox zip, and the sources zip AMO asks for |
| `npm test` | Tests the sync engine against a simulated LeetCode and GitHub |
| `npm run test:browser` | Tests the built extension in Chrome (set `CHROME` to its path) |
| `npm run check` | Type check |

## Publishing

See [STORE_LISTING.md](STORE_LISTING.md) for the listing text and permission justifications, and [PRIVACY.md](PRIVACY.md) for the privacy policy. Bump `version` in `package.json` before each upload.

# GrindStuck

My LeetCode solutions, one folder per problem, and a site that shows them as a day-by-day heatmap.

**Site:** https://thetyai.github.io/GrindStuck/

## Layout

```
leetcode/      every LeetCode problem, one folder each, and nothing else
extension/     GrindStuck Sync, the browser extension that pushes each accepted solve into leetcode/
site/          the site (Log: solved counts, a scrollable month-by-month heatmap and each day's problems; Topics: problems by technique), built from leetcode/ and deployed to GitHub Pages on every push to main
.github/       the workflow that builds and deploys the site
```

All solutions live under `leetcode/`. Another platform would get its own folder beside it (for example `codeforces/`), in the same shape.

Each problem folder:

```
leetcode/0746-min-cost-climbing-stairs/
  solution.cpp   the latest accepted solution
  meta.json      number, title, difficulty, topics, language, runtime, memory, percentiles, solve times
  README.md      link to the problem on LeetCode
```

Folder numbers are the ones LeetCode shows on the problem page. Only the latest accepted solution of each problem is kept; older versions are in the git history.

## Site

```
cd site
npm install
npm run dev      # reads ../leetcode, then serves the site
npm run build    # writes site/dist
```

Solve days are counted in `Asia/Kolkata` time. Set `SITE_TIME_ZONE` to change it (also in `.github/workflows/site.yml`).

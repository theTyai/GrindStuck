# Store listing

Text and answers to paste into the Chrome Web Store, Microsoft Edge Add-ons and Firefox Add-ons (AMO) forms.

## Name

GrindStuck Sync

## Summary (132 characters max)

Keeps your latest accepted LeetCode solution to every problem in a GitHub repo of yours, and shows when one is missing.

## Category

Chrome and Edge: Developer Tools. Firefox: Other.

## Description

GrindStuck Sync keeps a GitHub repository of your LeetCode solutions up to date, without you doing anything after setup.

Every problem gets one folder, `leetcode/0746-min-cost-climbing-stairs/`, holding:
- your latest accepted solution (`solution.cpp`, `solution.py`, `solution.sql`, …)
- `meta.json` with the title, difficulty, topics, language, runtime, memory and how they compare, and when you solved it
- a short README with a link to the problem

Solve it again and the folder is updated, so the repo always shows your best and latest work, not a pile of attempts.

It doesn't rely on catching the Submit button. It compares your LeetCode history with the repo and pushes the difference, after each submission, every 30 minutes and when the browser starts. Close the tab straight after submitting, lose your connection, or restart the browser: the solve still arrives.

- Imports your older solves when you ask, one folder per problem
- Holds contest solves until the contest is over
- Shows "solved on LeetCode" next to "up to date on GitHub", so you can see nothing is missing
- Uses LeetCode's own problem numbers
- Works with any language LeetCode offers

Your GitHub token stays in this browser and is sent only to GitHub. Nothing is sent anywhere else. No tracking.

## Privacy policy URL

Link to `extension/PRIVACY.md` in the public repository, for example
`https://github.com/<owner>/<repo>/blob/main/extension/PRIVACY.md`.

## Single purpose (Chrome Web Store)

Copy the user's accepted LeetCode solutions into a GitHub repository the user chooses.

## Permission justifications

| Permission | Why it is needed |
|---|---|
| `storage` | Keeps the user's settings (repository, token, time zone) and the sync queue on this computer, so a sync interrupted by a browser restart continues where it stopped. |
| `alarms` | Runs the sync every 30 minutes and retries after a network error or rate limit, so no solve is missed while the service worker sleeps. |
| `webRequest` | Notices that a submission to leetcode.com has finished being judged, to start a sync right away. Read-only: no request is blocked, changed or recorded. Only leetcode.com submission URLs are observed. |
| `declarativeNetRequestWithHostAccess` | LeetCode answers its API only for requests that come from leetcode.com. One session rule sets the Origin and Referer headers on the extension's own requests to leetcode.com/graphql. It applies only to requests the extension itself makes. |
| Host `https://leetcode.com/*` | Reads the signed-in user's submission history, accepted code and problem details. |
| Host `https://api.github.com/*` | Writes the solutions into the user's chosen repository with the token the user provides. |

Remote code: none. All code is in the package.

## Data use disclosures (Chrome Web Store)

- Collected: **Authentication information** (the GitHub token the user pastes in, stored locally, sent only to GitHub) and **Website content** (the user's LeetCode code and stats, sent only to the user's GitHub repository).
- Certify: not sold to third parties; not used for purposes unrelated to the single purpose; not used for creditworthiness or lending.

## Firefox data collection (AMO)

The manifest declares `websiteContent` and `authenticationInfo` as required, for the same reasons. Firefox shows this at install.

## Screenshots

1280×800 or 640×400. Suggested: the setup page, the popup with both counters equal, the popup holding a contest solve, a repository folder on GitHub.

## Test instructions for reviewers

1. Install, then on the setup page enter any repository you can write to (it must have at least one commit) and a fine-grained token with Contents: Read and write on that repository.
2. Sign in to leetcode.com in the same browser and submit an accepted solution to any problem.
3. Within a minute the solution appears in the repository under `leetcode/`, and the popup shows the counters.

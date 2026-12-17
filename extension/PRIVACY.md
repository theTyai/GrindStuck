# GrindStuck Sync privacy policy

Last updated: 17 December 2026

GrindStuck Sync copies your accepted LeetCode solutions into a GitHub repository that you choose. This page says what it touches and where that goes.

## What it reads

- **From leetcode.com**, using the LeetCode sign-in you already have in this browser: your username, your submission history (submission id, time, status, problem), and for accepted submissions the code, language, runtime and memory figures. It also reads public details about each problem: number, title, difficulty, topics and acceptance rate.
- **From api.github.com**, using the token you paste in: your GitHub username, name and numeric id (to sign commits), whether the token can write to the repository, and the files the extension keeps in that repository.

It does not read pages you browse, your LeetCode password, other tabs, or anything on any other site. It watches requests to leetcode.com only to notice that a submission has finished, so it can sync straight away. It does not read or change those requests.

## Where it goes

- Your solutions and their stats are sent **only to GitHub**, into the repository you picked, using your token.
- Nothing is sent to the extension's author or to any other server. There is no analytics, tracking, advertising, or crash reporting.

## What is stored

In the browser's local extension storage, on this computer only (not synced to a Google, Microsoft or Mozilla account):

- your settings: repository name, GitHub token, time zone, LeetCode username;
- the sync's working state: ids and times of your accepted submissions, cached problem details, and which problems are up to date on GitHub.

Removing the extension deletes all of it. You can revoke the token at any time at https://github.com/settings/personal-access-tokens.

## Sharing

The extension does not sell or share any data. Whether the repository is public is your choice on GitHub. If it is public, your solutions are visible to anyone there.

## Contact

Open an issue in the repository the extension was published from.

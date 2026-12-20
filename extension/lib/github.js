import { buildMeta, commitMessage, entryFromMeta, folderFor, gitBlobSha, isoIn, metaFolder, readme, solutionName } from './format';
import { SyncError } from './state';

const API = 'https://api.github.com';

class HttpError extends Error {
  constructor(status, message) {
    super(message);
    this.status = status;
  }
}

export class GitHub {
  branch = '';
  author = null;

  constructor(fetcher, now, repo, token) {
    this.fetcher = fetcher;
    this.now = now;
    this.repo = repo;
    this.token = token;
  }

  async call(method, path, body) {
    let res;
    try {
      res = await this.fetcher(API + path, {
        method,
        cache: 'no-store',
        headers: {
          authorization: `Bearer ${this.token}`,
          accept: 'application/vnd.github+json',
          ...(body ? { 'content-type': 'application/json' } : {}),
        },
        body: body ? JSON.stringify(body) : undefined,
        signal: AbortSignal.timeout(25_000),
      });
    } catch {
      throw new SyncError('network', "Can't reach GitHub. Will try again.");
    }
    if (res.ok) return res.json();

    const message = (await res.json().catch(() => null))?.message ?? '';
    if (res.status === 401) {
      throw new SyncError('github-auth', 'GitHub no longer accepts the token. It may have expired. Add a new one in settings.');
    }
    const wait = Number(res.headers.get('retry-after'));
    const reset = res.headers.get('x-ratelimit-remaining') === '0' ? Number(res.headers.get('x-ratelimit-reset')) : 0;
    if (res.status === 429 || (res.status === 403 && (wait || reset || /rate limit/i.test(message)))) {
      throw new SyncError('rate', 'GitHub asked us to slow down. Will continue on its own.', wait ? this.now() + wait : reset || this.now() + 120);
    }
    if (res.status === 403) {
      throw new SyncError('github-auth', `The token can't write to ${this.repo}. It needs "Contents: Read and write" for that repo.`);
    }
    if (res.status >= 500) throw new SyncError('network', `GitHub answered with error ${res.status}. Will try again.`);
    throw new HttpError(res.status, message);
  }

  /** Confirms the repo exists and the token can push to it. */
  async connect() {
    if (this.branch) return;
    let repo;
    try {
      repo = await this.call('GET', `/repos/${this.repo}`);
    } catch (e) {
      if (e instanceof HttpError && e.status === 404) {
        throw new SyncError('github-auth', `The token can't see ${this.repo}. Check the name, and that the token includes this repo.`);
      }
      throw e;
    }
    if (repo.permissions && !repo.permissions.push) {
      throw new SyncError('github-auth', `The token can't write to ${this.repo}. It needs "Contents: Read and write" for that repo.`);
    }
    const user = await this.call('GET', '/user');
    // This address links commits to the account without exposing a real email.
    this.author = { name: user.name || user.login, email: `${user.id}+${user.login}@users.noreply.github.com` };
    this.branch = repo.default_branch;
  }

  /** Proves the token can write. Stores one loose blob that no branch points at, so nothing shows up in the repo. */
  async checkWrite() {
    await this.connect();
    await this.head();
    try {
      await this.call('POST', `/repos/${this.repo}/git/blobs`, { content: 'GrindStuck Sync access check', encoding: 'utf-8' });
    } catch (e) {
      if (e instanceof HttpError) {
        throw new SyncError('github-auth', `The token can't write to ${this.repo}. It needs "Contents: Read and write" for that repo.`);
      }
      throw e;
    }
  }

  async head() {
    try {
      const ref = await this.call('GET', `/repos/${this.repo}/git/ref/heads/${this.branch}`);
      const commit = await this.call('GET', `/repos/${this.repo}/git/commits/${ref.object.sha}`);
      return { commit: commit.sha, tree: commit.tree.sha };
    } catch (e) {
      if (e instanceof HttpError && (e.status === 404 || e.status === 409)) {
        throw new SyncError('other', `${this.repo} is empty. Add a README on GitHub first, then sync again.`);
      }
      throw e;
    }
  }

  async tree(sha) {
    const listing = await this.call('GET', `/repos/${this.repo}/git/trees/${sha}?recursive=1`);
    if (listing.truncated) throw new SyncError('other', `${this.repo} has too many files for GitHub to list.`);
    return listing.tree.filter((f) => f.type === 'blob').map((f) => ({ path: f.path, sha: f.sha }));
  }

  async blob(sha) {
    const b = await this.call('GET', `/repos/${this.repo}/git/blobs/${sha}`);
    const bytes = Uint8Array.from(atob(String(b.content).replace(/\s/g, '')), (c) => c.charCodeAt(0));
    return new TextDecoder().decode(bytes);
  }

  /**
   * What the repo holds, by problem slug. The repo itself is the record, so it can't drift.
   * Only meta.json files that changed since last time are downloaded.
   */
  async index(cache) {
    await this.connect();
    const { tree } = await this.head();
    const repo = {};
    const next = {};
    for (const f of await this.tree(tree)) {
      const folder = metaFolder(f.path);
      if (!folder) continue;
      let entry = cache[f.sha];
      if (!entry) {
        const read = entryFromMeta(await this.blob(f.sha));
        // A meta.json that can't be read counts as missing, so the problem is pushed again and the file fixed.
        if (!read) continue;
        entry = read;
      }
      next[f.sha] = entry;
      const have = repo[entry.slug];
      if (!have || entry.ts > have.ts) repo[entry.slug] = { folder, id: entry.id, ts: entry.ts };
    }
    return { repo, cache: next };
  }

  /**
   * One commit per problem, dated when it was solved, or with `bulk` one commit for
   * the whole batch, which keeps a first import of hundreds of problems quick and
   * within GitHub's limits. The folder keeps only the latest accepted solution.
   * The branch moves once, at the end, so either the whole batch arrives or none of it does.
   */
  async push(solves, timeZone, bulk = false) {
    await this.connect();
    for (let attempt = 0; ; attempt++) {
      const head = await this.head();
      // path -> blob sha, kept up to date as the batch builds on itself
      const files = new Map((await this.tree(head.tree)).map((f) => [f.path, f.sha]));
      const metas = new Map();
      const result = { pushed: [], failed: [], metas: {} };
      let { commit, tree } = head;
      /** Bulk mode: every change of the batch, by path, and the solves they belong to. */
      const pending = new Map();
      const inBulk = [];

      for (const s of solves) {
        const q = s.question;
        const folder = folderFor(q);
        // The same problem under another folder name, e.g. saved with a wrong number. It moves here.
        const others = [...new Set([...files.keys()]
          .map((p) => /^(leetcode\/\d+-([^/]+))\//.exec(p))
          .filter((m) => m && m[2] === q.slug && m[1] !== folder)
          .map((m) => m[1]))];
        let old;
        try {
          old = metas.has(folder) ? metas.get(folder) : await this.readMeta([folder, ...others], files);
        } catch (e) {
          if (e instanceof SyncError) throw e;
          result.failed.push({ id: s.id, message: e.message });
          continue;
        }
        // An older submission never replaces a newer one that is already there.
        if (old?.latest && typeof old.latest.id === 'number' && old.latest.id > s.id) {
          result.pushed.push(s);
          continue;
        }
        const meta = buildMeta(old, s);
        metas.set(folder, meta);
        const name = solutionName(s.lang);
        const put = (path, content) => ({ path, mode: '100644', type: 'blob', content });
        const drop = (path) => ({ path, mode: '100644', type: 'blob', sha: null });
        const metaText = JSON.stringify(meta, null, 2) + '\n';
        const changes = [
          put(`${folder}/${name}`, s.code.endsWith('\n') ? s.code : s.code + '\n'),
          put(`${folder}/meta.json`, metaText),
        ];
        if (!files.has(`${folder}/README.md`)) changes.push(put(`${folder}/README.md`, readme(q)));
        const gone = [];
        for (const p of files.keys()) {
          const inFolder = p.startsWith(`${folder}/`) && /^solution\.[^/]+$/.test(p.slice(folder.length + 1)) && p !== `${folder}/${name}`;
          const elsewhere = others.some((o) => p.startsWith(`${o}/`));
          if (inFolder || elsewhere) gone.push(p);
        }
        changes.push(...gone.map(drop));
        gone.forEach((p) => files.delete(p));
        for (const p of [`${folder}/${name}`, `${folder}/meta.json`, `${folder}/README.md`]) files.set(p, files.get(p) ?? '');
        if (bulk) {
          for (const c of changes) pending.set(c.path, c);
          inBulk.push(s);
        } else {
          ({ tree, commit } = await this.commit(tree, commit, changes, commitMessage(s), isoIn(s.ts, timeZone)));
        }
        result.pushed.push(s);
        result.metas[await gitBlobSha(metaText)] = { slug: q.slug, id: s.id, ts: s.ts };
      }

      if (pending.size) {
        const latest = inBulk.reduce((a, b) => (b.ts > a.ts ? b : a));
        const n = inBulk.length;
        const message = `Add ${n} ${n === 1 ? 'problem' : 'problems'} from LeetCode\n\n`
          + inBulk.map((s) => commitMessage(s).split('\n')[0]).join('\n');
        ({ tree, commit } = await this.commit(tree, commit, [...pending.values()], message, isoIn(latest.ts, timeZone)));
      }
      if (commit === head.commit) return result;
      try {
        await this.call('PATCH', `/repos/${this.repo}/git/refs/heads/${this.branch}`, { sha: commit, force: false });
        return result;
      } catch (e) {
        // Someone else pushed in the meantime. Start again on top of their commit.
        const moved = e instanceof HttpError && (e.status === 422 || e.status === 409) && !/protect|rule/i.test(e.message);
        if (moved && attempt < 4) continue;
        if (e instanceof HttpError) throw new SyncError('other', `GitHub refused the push: ${e.message}`);
        throw e;
      }
    }
  }

  async commit(base, parent, changes, message, date) {
    const newTree = await this.call('POST', `/repos/${this.repo}/git/trees`, { base_tree: base, tree: changes });
    const who = { ...this.author, date };
    const newCommit = await this.call('POST', `/repos/${this.repo}/git/commits`, {
      message, tree: newTree.sha, parents: [parent], author: who, committer: who,
    });
    return { tree: newTree.sha, commit: newCommit.sha };
  }

  /** The first readable meta.json among these folders. Files written earlier in this batch aren't on GitHub yet, so they're skipped. */
  async readMeta(folders, files) {
    for (const folder of folders) {
      const sha = files.get(`${folder}/meta.json`);
      if (!sha) continue;
      try {
        const meta = JSON.parse(await this.blob(sha));
        if (meta && typeof meta === 'object' && !Array.isArray(meta)) return meta;
      } catch (e) {
        if (e instanceof SyncError) throw e;
      }
      // Not valid JSON: it gets replaced with a good one.
    }
    return null;
  }
}

/**
 * Every call to LeetCode lives in this file. The endpoint is the one their own
 * site uses. It is not a public API, so if LeetCode changes it, fix it here.
 */
import { SyncError, type Question, type Solve } from './types';

const URL_GRAPHQL = 'https://leetcode.com/graphql/';

const Q_ME = `query { userStatus { isSignedIn username } }`;
const Q_HISTORY = `query ($offset: Int!, $limit: Int!, $slug: String) {
  submissionList(offset: $offset, limit: $limit, questionSlug: $slug) {
    hasNext
    submissions { id timestamp statusDisplay isPending title titleSlug }
  }
}`;
const Q_QUESTION = `query ($slug: String!) {
  question(titleSlug: $slug) { questionFrontendId title titleSlug difficulty acRate topicTags { name slug } }
}`;
const Q_DETAILS = `query ($id: Int!) {
  submissionDetails(submissionId: $id) {
    code timestamp runtime runtimeDisplay runtimePercentile memory memoryDisplay memoryPercentile
    lang { name verboseName }
  }
}`;

export interface HistoryItem {
  id: number;
  ts: number;
  slug: string;
  title: string;
  accepted: boolean;
  pending: boolean;
}

export class LeetCode {
  constructor(private fetcher: typeof fetch, private now: () => number) {}

  private async query(query: string, variables: Record<string, unknown> = {}): Promise<any> {
    let res: Response;
    try {
      res = await this.fetcher(URL_GRAPHQL, {
        method: 'POST',
        credentials: 'include',
        headers: { 'content-type': 'application/json' },
        body: JSON.stringify({ query, variables }),
        signal: AbortSignal.timeout(25_000),
      });
    } catch {
      throw new SyncError('network', "Can't reach LeetCode. Will try again.");
    }
    if (res.status === 429 || res.status === 403) {
      throw new SyncError('rate', 'LeetCode asked us to slow down. Will continue on its own.', this.now() + 120);
    }
    if (!res.ok) throw new SyncError('network', `LeetCode answered with error ${res.status}. Will try again.`);
    const body = await res.json().catch(() => null);
    if (!body?.data) {
      const why = body?.errors?.[0]?.message;
      throw new SyncError('other', `LeetCode's answer wasn't readable${why ? `: ${why}` : ''}.`);
    }
    return body.data;
  }

  /** Signed-in username, or null. */
  async me(): Promise<string | null> {
    const { userStatus } = await this.query(Q_ME);
    return userStatus?.isSignedIn ? userStatus.username : null;
  }

  async history(offset: number, limit = 20): Promise<{ items: HistoryItem[]; hasNext: boolean }> {
    const { submissionList } = await this.query(Q_HISTORY, { offset, limit });
    if (!Array.isArray(submissionList?.submissions)) {
      throw new SyncError('other', "LeetCode didn't return your submission history. Will try again.");
    }
    return {
      hasNext: Boolean(submissionList.hasNext),
      items: submissionList.submissions.map((s: any) => ({
        id: Number(s.id),
        ts: Number(s.timestamp),
        slug: s.titleSlug,
        title: s.title,
        accepted: s.statusDisplay === 'Accepted',
        // LeetCode sends the text "Not Pending" once judging is over.
        pending: Boolean(s.isPending && s.isPending !== 'Not Pending'),
      })),
    };
  }

  async question(slug: string): Promise<Question> {
    const { question: q } = await this.query(Q_QUESTION, { slug });
    if (!q) throw new Error(`LeetCode has no details for "${slug}"`);
    return {
      id: Number(q.questionFrontendId),
      slug: q.titleSlug,
      title: q.title,
      difficulty: q.difficulty,
      topics: q.topicTags ?? [],
      acceptance: typeof q.acRate === 'number' ? Math.round(q.acRate * 10) / 10 : null,
    };
  }

  async solve(id: number, question: Question, history: Solve['history'] = []): Promise<Solve> {
    const { submissionDetails: d } = await this.query(Q_DETAILS, { id });
    if (!d || typeof d.code !== 'string') throw new Error("LeetCode didn't return the code");
    const num = (x: unknown) => (typeof x === 'number' ? x : null);
    return {
      id,
      ts: Number(d.timestamp),
      code: d.code,
      lang: d.lang?.name ?? 'unknown',
      langName: d.lang?.verboseName ?? 'Unknown language',
      runtime: d.runtimeDisplay ?? null,
      runtimeMs: num(d.runtime),
      runtimeBeats: num(d.runtimePercentile),
      memory: d.memoryDisplay ?? null,
      memoryBytes: num(d.memory),
      memoryBeats: num(d.memoryPercentile),
      question,
      history: history.some((h) => h.id === id) ? history : [...history, { id, ts: Number(d.timestamp) }],
    };
  }
}

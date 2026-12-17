export interface Config {
  /** owner/name */
  repo: string;
  token: string;
  /** Decides the commit date's offset, so GitHub shows a late-night solve on the right day. */
  timeZone: string;
  /** Only problems whose latest accepted solve is at or after this time (unix seconds) are pushed. 0 means everything. */
  importSince: number;
  /** LeetCode account this repo belongs to. Filled in on the first sync. */
  username?: string;
}

export interface Accepted {
  ts: number;
  slug: string;
  title: string;
}

export interface Question {
  /** The number LeetCode shows on the problem page (questionFrontendId). */
  id: number;
  slug: string;
  title: string;
  difficulty: string;
  topics: { name: string; slug: string }[];
  acceptance: number | null;
}

export interface Solve {
  id: number;
  ts: number;
  code: string;
  lang: string;
  langName: string;
  runtime: string | null;
  runtimeMs: number | null;
  runtimeBeats: number | null;
  memory: string | null;
  memoryBytes: number | null;
  memoryBeats: number | null;
  question: Question;
  /** Every accepted submission of this problem that we know of, this one included. */
  history: { id: number; ts: number }[];
}

/**
 * The contents of leetcode/<number>-<slug>/meta.json. The website reads these.
 * The folder holds only the latest accepted solution, in `file`.
 */
export interface ProblemMeta {
  schema: 1;
  number: number;
  slug: string;
  title: string;
  url: string;
  difficulty: string;
  topics: { name: string; slug: string }[];
  acceptance: number | null;
  file: string;
  latest: {
    /** LeetCode submission id. null for solutions imported from LeetHub, which didn't record it. */
    id: number | null;
    solvedAt: string;
    lang: string;
    langName: string;
    runtime: string | null;
    runtimeMs: number | null;
    runtimeBeats: number | null;
    memory: string | null;
    memoryBytes: number | null;
    memoryBeats: number | null;
  };
  /** Every accepted submission, oldest first. Only the latest one's code is kept. */
  solves: { id: number | null; solvedAt: string }[];
}

/** What the repo holds for one problem, read from its meta.json. */
export interface RepoEntry {
  folder: string;
  /** Latest submission id in the repo, or null if unknown (LeetHub import). */
  id: number | null;
  /** When that latest solve happened, unix seconds. */
  ts: number;
}

export type ErrorKind = 'setup' | 'leetcode-signin' | 'wrong-account' | 'github-auth' | 'rate' | 'network' | 'other';

export interface State {
  /** Every accepted submission LeetCode has told us about, by submission id. */
  accepted: Record<string, Accepted>;
  /** What the repo holds, by problem slug. Read from the repo at the start of every sync. */
  repo: Record<string, RepoEntry>;
  /** meta.json contents by git blob sha, so unchanged files aren't downloaded again. */
  metaCache: Record<string, { slug: string; id: number | null; ts: number }>;
  /** All history up to this submission id has been read. */
  scannedTo: number;
  fullScanDone: boolean;
  /** A long scan that was interrupted continues from here. */
  scan: { offset: number; maxId: number; minPending: number | null } | null;
  questions: Record<string, Question>;
  /** Single submissions that failed. They retry on their own and never block the others. */
  failures: Record<string, { tries: number; nextAt: number; message: string }>;
  /** A problem that stops everything, such as a missing sign-in. */
  error: { kind: ErrorKind; message: string; tries: number; nextAt: number; step?: string; at?: number } | null;
  recent: { id: number; number: number; title: string; difficulty: string; folder: string }[];
  running: boolean;
  /** What the running sync is doing, shown in the popup, and kept with an error. */
  step: string;
  /** Last sign of life from a running sync, unix seconds. A running sync that goes quiet has been stopped by the browser. */
  heartbeat: number;
  /** Solutions read from LeetCode but not on GitHub yet, by submission id. A sync that was stopped carries on from these. */
  fetched: Record<string, Solve>;
  lastOk: number;
}

/** A running sync that has not shown progress for this long was stopped, usually by the browser. */
export const STALE_AFTER = 120;

export const emptyState = (): State => ({
  accepted: {},
  repo: {},
  metaCache: {},
  scannedTo: 0,
  fullScanDone: false,
  scan: null,
  questions: {},
  failures: {},
  error: null,
  recent: [],
  running: false,
  step: '',
  heartbeat: 0,
  fetched: {},
  lastOk: 0,
});

export class SyncError extends Error {
  constructor(
    public kind: ErrorKind,
    message: string,
    /** Earliest time to try again, unix seconds. */
    public retryAt = 0,
  ) {
    super(message);
  }
}

import { use, useSyncExternalStore } from 'react';

export type Difficulty = 'Easy' | 'Medium' | 'Hard' | string;

export interface Problem {
  number: number;
  slug: string;
  title: string;
  url: string;
  difficulty: Difficulty;
  topics: string[];
  acceptance: number | null;
  folder: string;
  file: string;
  lang: string;
  langName: string;
  runtime: string | null;
  runtimeBeats: number | null;
  memory: string | null;
  memoryBeats: number | null;
  solvedAt: string | null;
  days: string[];
  lines: number;
  maxDepth: number;
  depth: number[];
}

export interface Index {
  timeZone: string;
  today: string;
  generatedAt: string;
  repo: string | null;
  problems: Problem[];
}

export interface Code {
  number: number;
  code: string;
  html: string;
  depths: number[];
}

/** A day with at least one solve. Days without solves are never listed. */
export interface Day {
  date: string;
  problems: Problem[];
}

const base = import.meta.env.BASE_URL;
const cache = new Map<string, Promise<unknown>>();
function load<T>(path: string): Promise<T> {
  if (!cache.has(path)) {
    cache.set(path, fetch(base + path).then((r) => {
      if (!r.ok) throw new Error(`${path}: ${r.status}`);
      return r.json();
    }));
  }
  return cache.get(path) as Promise<T>;
}

export const useIndex = () => use(load<Index>('data/index.json'));
export const useCode = (n: number) => use(load<Code>(`data/problems/${n}.json`));

export const DIFFICULTIES = ['Easy', 'Medium', 'Hard'] as const;
/** The only colours on the site. */
export const DIFFICULTY_COLOR: Record<string, string> = { Easy: '#3fc1b0', Medium: '#f0b34a', Hard: '#f0607e' };
export const colorFor = (d: Difficulty) => DIFFICULTY_COLOR[d] ?? '#8d99ab';
const rank = (p: Problem) => ({ Easy: 0, Medium: 1, Hard: 2 })[p.difficulty] ?? 3;

/**
 * Constellations. A problem joins the first family any of its topics belongs to,
 * so specific techniques win over the catch-all ones (almost everything is an Array).
 */
export const FAMILIES: { name: string; topics: string[] }[] = [
  { name: 'SQL', topics: ['Database', 'Shell', 'Pandas'] },
  { name: 'Dynamic Programming', topics: ['Dynamic Programming', 'Memoization'] },
  { name: 'Graphs', topics: ['Graph Theory', 'Graph', 'Breadth-First Search', 'Depth-First Search', 'Union-Find', 'Topological Sort', 'Shortest Path', 'Eulerian Circuit', 'Minimum Spanning Tree', 'Strongly Connected Component', 'Biconnected Component'] },
  { name: 'Trees', topics: ['Tree', 'Binary Tree', 'Binary Search Tree', 'Trie', 'Segment Tree', 'Binary Indexed Tree'] },
  { name: 'Linked Lists', topics: ['Linked List', 'Doubly-Linked List'] },
  { name: 'Backtracking', topics: ['Backtracking', 'Recursion'] },
  { name: 'Stacks & Queues', topics: ['Stack', 'Monotonic Stack', 'Queue', 'Monotonic Queue'] },
  { name: 'Heaps', topics: ['Heap (Priority Queue)'] },
  { name: 'Binary Search', topics: ['Binary Search'] },
  { name: 'Windows & Pointers', topics: ['Sliding Window', 'Two Pointers'] },
  { name: 'Prefix Sums', topics: ['Prefix Sum'] },
  { name: 'Bits', topics: ['Bit Manipulation', 'Bitmask'] },
  { name: 'Greedy', topics: ['Greedy'] },
  { name: 'Hashing', topics: ['Hash Table', 'Counting', 'Hash Function'] },
  { name: 'Math', topics: ['Math', 'Number Theory', 'Geometry', 'Combinatorics', 'Probability and Statistics'] },
  { name: 'Strings', topics: ['String', 'String Matching'] },
  { name: 'Sorting', topics: ['Sorting', 'Counting Sort', 'Bucket Sort', 'Merge Sort'] },
  { name: 'Simulation', topics: ['Simulation', 'Matrix'] },
  { name: 'Arrays', topics: ['Array'] },
];
const familyByTopic = new Map(FAMILIES.flatMap((f) => f.topics.map((t) => [t, f.name] as const)));
export const familyOfTopic = (t: string) => familyByTopic.get(t) ?? 'Other';
export function familyOf(p: Problem): string {
  let best = 'Other';
  let at = Infinity;
  for (const t of p.topics) {
    const i = FAMILIES.findIndex((f) => f.name === familyByTopic.get(t));
    if (i >= 0 && i < at) [best, at] = [FAMILIES[i]!.name, i];
  }
  return best;
}
export const familyId = (name: string) => `c-${name.toLowerCase().replace(/[^a-z0-9]+/g, '-')}`;

export interface Constellation {
  name: string;
  problems: Problem[];
}
const constellationCache = new WeakMap<Index, Constellation[]>();
/** Families with at least one problem, largest first. */
export function constellations(index: Index): Constellation[] {
  const known = constellationCache.get(index);
  if (known) return known;
  const by = new Map<string, Problem[]>();
  for (const p of index.problems) by.set(familyOf(p), [...(by.get(familyOf(p)) ?? []), p]);
  const out = [...by].map(([name, problems]) => ({ name, problems: problems.sort((a, b) => rank(a) - rank(b) || a.number - b.number) }))
    .sort((a, b) => b.problems.length - a.problems.length || a.name.localeCompare(b.name));
  constellationCache.set(index, out);
  return out;
}

const dayCache = new WeakMap<Index, Day[]>();
/** Days with solves, newest first. */
export function solvedDays(index: Index): Day[] {
  const known = dayCache.get(index);
  if (known) return known;
  const by = new Map<string, Problem[]>();
  for (const p of index.problems) for (const d of p.days) by.set(d, [...(by.get(d) ?? []), p]);
  const out = [...by].sort((a, b) => b[0].localeCompare(a[0]))
    .map(([date, ps]) => ({ date, problems: ps.sort((a, b) => rank(a) - rank(b) || a.number - b.number) }));
  dayCache.set(index, out);
  return out;
}

/** Whole days between two "YYYY-MM-DD" dates. */
export const daysBetween = (a: string, b: string) => Math.round(Math.abs(Date.parse(a) - Date.parse(b)) / 86400000);

export function formatDay(date: string, style: 'long' | 'short' = 'long'): string {
  return new Date(`${date}T12:00:00Z`).toLocaleDateString('en-GB', {
    timeZone: 'UTC',
    weekday: style === 'long' ? 'long' : 'short',
    day: 'numeric',
    month: style === 'long' ? 'long' : 'short',
    year: 'numeric',
  });
}

export function ago(date: string, today: string): string {
  const n = daysBetween(date, today);
  return n === 0 ? 'today' : n === 1 ? 'yesterday' : `${n} days ago`;
}

export const githubFolder = (index: Index, p: Problem) => (index.repo ? `https://github.com/${index.repo}/tree/HEAD/${p.folder}` : null);

/** Counted as numbers only, never drawn as a calendar. */
export function streaks(index: Index): { current: number; longest: number; active: number } {
  const days = solvedDays(index).map((d) => d.date);
  let longest = 0;
  let run = 0;
  for (let i = 0; i < days.length; i++) {
    run = i > 0 && daysBetween(days[i - 1]!, days[i]!) === 1 ? run + 1 : 1;
    longest = Math.max(longest, run);
  }
  let current = 0;
  if (days[0] && daysBetween(days[0], index.today) <= 1) {
    current = 1;
    while (current < days.length && daysBetween(days[current - 1]!, days[current]!) === 1) current++;
  }
  return { current, longest, active: days.length };
}

function media(query: string) {
  return useSyncExternalStore(
    (cb) => {
      const m = matchMedia(query);
      m.addEventListener('change', cb);
      return () => m.removeEventListener('change', cb);
    },
    () => matchMedia(query).matches,
  );
}
export const useReducedMotion = () => media('(prefers-reduced-motion: reduce)');

let webgl: boolean | undefined;
/** Checked once. The test context is released straight away, since browsers allow only a few at a time. */
export function hasWebGL(): boolean {
  if (webgl !== undefined) return webgl;
  try {
    const c = document.createElement('canvas');
    const ctx = c.getContext('webgl2') ?? c.getContext('webgl');
    webgl = Boolean(ctx);
    ctx?.getExtension('WEBGL_lose_context')?.loseContext();
  } catch {
    webgl = false;
  }
  return webgl;
}

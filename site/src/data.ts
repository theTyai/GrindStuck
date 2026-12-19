import { use } from 'react';
import { dayIn } from './day.js';

export type Difficulty = 'Easy' | 'Medium' | 'Hard' | string;

export interface Problem {
  number: number;
  slug: string;
  title: string;
  url: string;
  difficulty: Difficulty;
  topics: string[];
  /** leetcode/0001-two-sum */
  folder: string;
  /** solution.cpp */
  file: string;
  lang: string;
  langName: string;
  solvedAt: string | null;
  /** Every day it was solved on, oldest first, in the site's time zone. */
  days: string[];
}

export interface Index {
  timeZone: string;
  today: string;
  repo: string | null;
  /** Branch that solution links point at. */
  branch?: string;
  problems: Problem[];
}

/** A day with at least one solve. Days without solves are never listed. */
export interface Day {
  date: string;
  /** Easy first, then Medium, then Hard. */
  problems: Problem[];
  /** How many of each difficulty. */
  mix: Record<string, number>;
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

let index: Promise<Index> | undefined;
/** The site's data, with today taken from the clock so streaks and the heatmap don't wait for a rebuild. */
export const useIndex = () => use((index ??= load<Index>('data/index.json').then((i) => ({ ...i, today: dayIn(new Date(), i.timeZone) }))));

export const DIFFICULTIES = ['Easy', 'Medium', 'Hard'] as const;
/** LeetCode's own difficulty colours. */
const DIFFICULTY_COLOR: Record<string, string> = { Easy: '#1cbaba', Medium: '#ffb700', Hard: '#f63737' };
export const colorFor = (d: Difficulty) => DIFFICULTY_COLOR[d] ?? '#8a8a8a';
const rank = (p: Problem) => ({ Easy: 0, Medium: 1, Hard: 2 })[p.difficulty] ?? 3;

/**
 * Topic groves. A problem joins the first family any of its topics belongs to,
 * so specific techniques win over the catch-all ones (almost everything is an Array).
 */
const FAMILIES: { name: string; topics: string[] }[] = [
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
function familyOf(p: Problem): string {
  let best = 'Other';
  let at = Infinity;
  for (const t of p.topics) {
    const i = FAMILIES.findIndex((f) => f.name === familyByTopic.get(t));
    if (i >= 0 && i < at) [best, at] = [FAMILIES[i]!.name, i];
  }
  return best;
}
export const familyId = (name: string) => `c-${name.toLowerCase().replace(/[^a-z0-9]+/g, '-')}`;

export interface TopicGroup {
  name: string;
  problems: Problem[];
}
const groupCache = new WeakMap<Index, TopicGroup[]>();
/** Families with at least one problem, largest first. */
export function topicGroups(index: Index): TopicGroup[] {
  const known = groupCache.get(index);
  if (known) return known;
  const by = new Map<string, Problem[]>();
  for (const p of index.problems) by.set(familyOf(p), [...(by.get(familyOf(p)) ?? []), p]);
  const out = [...by].map(([name, problems]) => ({ name, problems: problems.sort((a, b) => rank(a) - rank(b) || a.number - b.number) }))
    .sort((a, b) => b.problems.length - a.problems.length || a.name.localeCompare(b.name));
  groupCache.set(index, out);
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
    .map(([date, ps]) => ({ date, problems: ps.sort((a, b) => rank(a) - rank(b) || a.number - b.number), mix: countMix(ps) }));
  dayCache.set(index, out);
  return out;
}

export function countMix(ps: Problem[]): Record<string, number> {
  const m: Record<string, number> = { Easy: 0, Medium: 0, Hard: 0 };
  for (const p of ps) m[p.difficulty] = (m[p.difficulty] ?? 0) + 1;
  return m;
}

const dateCache = new WeakMap<Index, Map<string, Day>>();
/**
 * The one record of what was solved when, by "YYYY-MM-DD" in the site's time zone.
 * The heatmap, the solved counts and the day list all read from this.
 */
export function byDate(index: Index): Map<string, Day> {
  let known = dateCache.get(index);
  if (!known) dateCache.set(index, (known = new Map(solvedDays(index).map((d) => [d.date, d]))));
  return known;
}

export function solutionUrl(index: Index, p: Problem): string | null {
  return index.repo ? `https://github.com/${index.repo}/blob/${index.branch || 'main'}/${p.folder}/${p.file}` : null;
}

/** Whole days between two "YYYY-MM-DD" dates. */
const daysBetween = (a: string, b: string) => Math.round(Math.abs(Date.parse(a) - Date.parse(b)) / 86400000);

/** Active days and streaks, counted in the site's time zone. */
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

/** LeetCode topic tags by how many problems carry them, most first. */
export function topicCounts(index: Index): { topic: string; count: number; mix: Record<string, number> }[] {
  const by = new Map<string, Problem[]>();
  for (const p of index.problems) for (const t of p.topics) by.set(t, [...(by.get(t) ?? []), p]);
  return [...by].map(([topic, ps]) => ({ topic, count: ps.length, mix: countMix(ps) }))
    .sort((a, b) => b.count - a.count || a.topic.localeCompare(b.topic));
}

export interface MonthTotal {
  /** "YYYY-MM" */
  month: string;
  total: number;
  mix: Record<string, number>;
  active: number;
}
/** Every month from the first solve to today, oldest first, counted the same way as the heatmap. */
export function monthTotals(index: Index): MonthTotal[] {
  const days = solvedDays(index);
  const first = days.at(-1)?.date.slice(0, 7) ?? index.today.slice(0, 7);
  const out: MonthTotal[] = [];
  for (let m = first; m <= index.today.slice(0, 7); ) {
    out.push({ month: m, total: 0, mix: { Easy: 0, Medium: 0, Hard: 0 }, active: 0 });
    const y = +m.slice(0, 4), mo = +m.slice(5, 7);
    m = mo === 12 ? `${y + 1}-01` : `${y}-${String(mo + 1).padStart(2, '0')}`;
  }
  const at = new Map(out.map((o) => [o.month, o]));
  for (const d of days) {
    const o = at.get(d.date.slice(0, 7));
    if (!o) continue;
    o.active++;
    for (const p of d.problems) {
      o.total++;
      o.mix[p.difficulty] = (o.mix[p.difficulty] ?? 0) + 1;
    }
  }
  return out;
}

export const MONTH_LONG = new Intl.DateTimeFormat('en-US', { month: 'long', year: 'numeric', timeZone: 'UTC' });
export const MONTH_SHORT = new Intl.DateTimeFormat('en-US', { month: 'short', timeZone: 'UTC' });
export const monthDate = (m: string) => new Date(`${m}-01T00:00:00Z`);

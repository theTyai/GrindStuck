/** Where every star goes. Plain numbers, so the page can use it without loading three.js. */
import type { Constellation, Problem } from '../data';

export interface Vec { x: number; y: number; z: number }
export interface Star {
  p: Problem;
  pos: Vec;
  size: number;
  cluster: number;
}
export interface Layout {
  stars: Star[];
  centers: { name: string; pos: Vec; radius: number }[];
  byNumber: Map<number, Star>;
  extent: number;
}

const GOLDEN = Math.PI * (3 - Math.sqrt(5));

/** Deterministic: the same repo always draws the same sky. */
export function layoutGalaxy(groups: Constellation[]): Layout {
  const stars: Star[] = [];
  const centers: Layout['centers'] = [];
  const byNumber = new Map<number, Star>();
  let extent = 4;
  groups.forEach((g, ci) => {
    const n = g.problems.length;
    const radius = 0.9 + 0.42 * Math.sqrt(n);
    // A flat spiral of clusters, biggest in the middle.
    const ring = ci === 0 ? 0 : 4.6 + 3.6 * Math.sqrt(ci) + radius * 0.8;
    const angle = ci * GOLDEN * 1.7;
    const center = { x: Math.cos(angle) * ring, y: Math.sin(ci * 1.3) * 2.2, z: Math.sin(angle) * ring };
    centers.push({ name: g.name, pos: center, radius });
    extent = Math.max(extent, ring + radius);
    g.problems.forEach((p, j) => {
      // Fibonacci sphere, filled from the middle outwards.
      const y = 1 - (2 * (j + 0.5)) / n;
      const r = Math.sqrt(1 - y * y);
      const t = j * GOLDEN + p.number * 0.001;
      const depth = Math.cbrt((j + 0.5) / n) * radius;
      const pos = { x: center.x + Math.cos(t) * r * depth, y: center.y + y * depth * 0.75, z: center.z + Math.sin(t) * r * depth };
      const star = { p, pos, size: 0.1 + 0.03 * Math.min(p.topics.length, 6), cluster: ci };
      stars.push(star);
      byNumber.set(p.number, star);
    });
  });
  return { stars, centers, byNumber, extent };
}


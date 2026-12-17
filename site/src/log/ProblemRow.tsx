import type { CSSProperties } from 'react';
import { colorFor, solutionUrl, type Index, type Problem } from '../data';

/** One problem: number and title (to LeetCode), difficulty, and the solution on GitHub. */
export function ProblemRow({ index, p }: { index: Index; p: Problem }) {
  const gh = solutionUrl(index, p);
  return (
    <li className="prow">
      <a href={p.url} target="_blank" rel="noreferrer" className="prow-title">
        <span className="num">{p.number}.</span> {p.title}
      </a>
      <span className="badge" style={{ '--c': colorFor(p.difficulty) } as CSSProperties}>{p.difficulty === 'Medium' ? 'Med.' : p.difficulty}</span>
      <span className="prow-links">
        <a href={p.url} target="_blank" rel="noreferrer" aria-label={`${p.title} on LeetCode`}>LeetCode</a>
        {gh && <a href={gh} target="_blank" rel="noreferrer" aria-label={`Solution to ${p.title} on GitHub`}>Solution</a>}
      </span>
    </li>
  );
}

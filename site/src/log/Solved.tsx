import { useState } from 'react';
import { DIFFICULTIES, colorFor } from '../data';

const SHORT: Record<string, string> = { Easy: 'Easy', Medium: 'Med.', Hard: 'Hard' };

/** LeetCode's solved card: a ring split by difficulty, the total inside, the three counts beside it. */
export function Solved({ mix }: { mix: Record<string, number> }) {
  const [hover, setHover] = useState<string | null>(null);
  const total = DIFFICULTIES.reduce((n, d) => n + (mix[d] ?? 0), 0);
  const r = 58;
  const sweep = 0.75; // three quarters of a circle, open at the bottom
  const c = 2 * Math.PI * r;
  const gap = 4;
  let at = 0;
  return (
    <div className="solved">
      <div className="solved-ring">
        <svg viewBox="0 0 140 140" role="img" aria-label={`${total} solved: ${DIFFICULTIES.map((d) => `${mix[d] ?? 0} ${d}`).join(', ')}`}>
          <circle cx="70" cy="70" r={r} className="ring-track" strokeDasharray={`${c * sweep} ${c}`} transform="rotate(135 70 70)" />
          {DIFFICULTIES.map((d) => {
            const n = mix[d] ?? 0;
            if (!n || !total) return null;
            const len = (n / total) * c * sweep;
            const arc = (
              <circle
                key={d}
                cx="70"
                cy="70"
                r={r}
                className={hover && hover !== d ? 'ring-arc dim' : 'ring-arc'}
                stroke={colorFor(d)}
                strokeDasharray={`${Math.max(0.5, len - gap)} ${c}`}
                strokeDashoffset={-at}
                transform="rotate(135 70 70)"
                onMouseEnter={() => setHover(d)}
                onMouseLeave={() => setHover(null)}
              />
            );
            at += len;
            return arc;
          })}
        </svg>
        <p className="ring-mid">
          <b>{hover ? mix[hover] ?? 0 : total}</b>
          <span>{hover ? `${total ? Math.round(((mix[hover] ?? 0) / total) * 100) : 0}% ${hover}` : 'Solved'}</span>
        </p>
      </div>
      <ul className="solved-split">
        {DIFFICULTIES.map((d) => (
          <li key={d} onMouseEnter={() => setHover(d)} onMouseLeave={() => setHover(null)} className={hover && hover !== d ? 'dim' : ''}>
            <span style={{ color: colorFor(d) }}>{SHORT[d]}</span>
            <b>{mix[d] ?? 0}</b>
          </li>
        ))}
      </ul>
    </div>
  );
}

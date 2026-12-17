import { useState } from 'react';
import { DIFFICULTIES, MONTH_LONG, MONTH_SHORT, colorFor, monthDate, monthTotals, type Index } from '../data';

const MONTHS = 12;

/** Easy, Medium and Hard solved per month, stacked, for the last 12 months. */
export function Trends({ index }: { index: Index }) {
  const months = monthTotals(index).slice(-MONTHS);
  const [hover, setHover] = useState<number | null>(null);
  const max = Math.max(1, ...months.map((m) => m.total));
  const shown = hover === null ? null : months[hover]!;
  return (
    <section className="panel trends" aria-labelledby="trend-h">
      <header className="sec-head">
        <h2 id="trend-h">Difficulty Trends</h2>
        <p className="keys">{DIFFICULTIES.map((d) => <span key={d}><i style={{ background: colorFor(d) }} />{d}</span>)}</p>
      </header>
      <p className="trend-read" aria-live="polite">
        {shown ? (
          <>
            <b>{MONTH_LONG.format(monthDate(shown.month))}</b> · {shown.total} solved
            {DIFFICULTIES.map((d) => <span key={d} style={{ color: colorFor(d) }}>{d} {shown.mix[d] ?? 0}</span>)}
          </>
        ) : (
          <>Hover a month to see its split.</>
        )}
      </p>
      <div className="trend-chart" role="img" aria-label={months.map((m) => `${MONTH_LONG.format(monthDate(m.month))}: ${DIFFICULTIES.map((d) => `${m.mix[d] ?? 0} ${d}`).join(', ')}`).join('; ')}>
        {months.map((m, i) => (
          <div key={m.month} className={hover !== null && hover !== i ? 'col dim' : 'col'} onMouseEnter={() => setHover(i)} onMouseLeave={() => setHover(null)}>
            <span className="col-n">{m.total || ''}</span>
            <span className="col-bar" style={{ height: `${(m.total / max) * 100}%` }}>
              {[...DIFFICULTIES].reverse().map((d) => (m.mix[d] ? <i key={d} style={{ flexGrow: m.mix[d], background: colorFor(d) }} /> : null))}
            </span>
            <span className="col-label">{MONTH_SHORT.format(monthDate(m.month))}</span>
          </div>
        ))}
      </div>
    </section>
  );
}

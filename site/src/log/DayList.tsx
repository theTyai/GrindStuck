import type { Day, Index } from '../data';
import { ProblemRow } from './ProblemRow';

const LONG = new Intl.DateTimeFormat('en-US', { weekday: 'short', month: 'short', day: 'numeric', year: 'numeric', timeZone: 'UTC' });

/** The picked day's questions. Scrolls inside its own box, so the heatmap below never moves. */
export function DayList({ index, date, day }: { index: Index; date: string; day: Day | undefined }) {
  const n = day?.problems.length ?? 0;
  return (
    <section className="panel daylist" aria-labelledby="daylist-h" aria-live="polite">
      <header>
        <h2 id="daylist-h">{LONG.format(new Date(`${date}T00:00:00Z`))}</h2>
        {n > 0 && <span>{n} {n === 1 ? 'problem' : 'problems'}</span>}
      </header>
      {day ? (
        <ol className="rows" key={date}>
          {day.problems.map((p) => <ProblemRow key={p.number} index={index} p={p} />)}
        </ol>
      ) : (
        <p className="empty">No problems solved on this day.</p>
      )}
    </section>
  );
}

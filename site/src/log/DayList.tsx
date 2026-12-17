import { DIFFICULTIES, colorFor, type Day, type Index } from '../data';
import { ProblemRow } from './ProblemRow';

const LONG = new Intl.DateTimeFormat('en-US', { weekday: 'long', month: 'long', day: 'numeric', year: 'numeric', timeZone: 'UTC' });

/** The picked day's questions. Grows with the day; a very long day scrolls inside. */
export function DayList({ index, date, day }: { index: Index; date: string; day: Day | undefined }) {
  const n = day?.problems.length ?? 0;
  return (
    <section className="panel daylist" aria-labelledby="daylist-h" aria-live="polite">
      <header>
        <h2 id="daylist-h">{LONG.format(new Date(`${date}T00:00:00Z`))}</h2>
        <p className="day-sum">
          <b>{n}</b> {n === 1 ? 'problem' : 'problems'} solved
          {day && DIFFICULTIES.map((d) => (day.mix[d] ? <span key={d} className="pill" style={{ color: colorFor(d) }}>{day.mix[d]} {d === 'Medium' ? 'Med.' : d}</span> : null))}
        </p>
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

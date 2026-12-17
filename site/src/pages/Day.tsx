import { useEffect } from 'react';
import { Link, useParams } from 'react-router';
import { CodeBlock, Stats, Swatch } from '../components/bits';
import { ago, formatDay, solvedDays, useIndex } from '../data';

/** One day of the log, with the code. */
export function DayPage() {
  const index = useIndex();
  const { date = '' } = useParams();
  const days = solvedDays(index);
  const i = days.findIndex((d) => d.date === date);
  const day = days[i];
  const valid = /^\d{4}-\d{2}-\d{2}$/.test(date);
  useEffect(() => {
    document.title = `${valid ? formatDay(date, 'short') : date} · GrindStuck`;
  }, [date, valid]);

  const newer = i > 0 ? days[i - 1] : undefined;
  const older = i >= 0 ? days[i + 1] : undefined;

  return (
    <article className="page">
      <p className="crumbs"><Link to="/log">Log</Link> / {date}</p>
      <h1>{valid ? formatDay(date) : date}</h1>
      <p className="lede">
        {day ? `${ago(date, index.today)} · ${day.problems.length} ${day.problems.length === 1 ? 'problem' : 'problems'} solved` : 'No solves recorded on this day.'}
      </p>
      <nav className="pager" aria-label="Days with solves">
        {older ? <Link to={`/day/${older.date}`}>← {older.date}</Link> : <span />}
        {newer ? <Link to={`/day/${newer.date}`}>{newer.date} →</Link> : <span />}
      </nav>
      {day?.problems.map((p) => (
        <section key={p.number} className="solve" aria-labelledby={`p${p.number}`}>
          <h2 id={`p${p.number}`}>
            <Swatch difficulty={p.difficulty} />
            <Link to={`/problem/${p.number}`}>{p.number}. {p.title}</Link>
            <span className="diff">{p.difficulty}</span>
          </h2>
          {p.days.length > 1 && <p className="note">Shown: the latest accepted solution, from {formatDay(p.days.at(-1)!, 'short')}.</p>}
          <Stats p={p} />
          <CodeBlock number={p.number} />
        </section>
      ))}
      {!day && <p><Link to="/log">Back to the log</Link></p>}
    </article>
  );
}

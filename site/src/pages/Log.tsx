import { Fragment, useEffect } from 'react';
import { Link } from 'react-router';
import { ago, colorFor, daysBetween, formatDay, solvedDays, useIndex, type Day } from '../data';

/** Like `git log`: newest first, one block per day with solves. Quiet stretches fold into a single line. */
export function LogPage() {
  const index = useIndex();
  const days = solvedDays(index);
  useEffect(() => {
    document.title = 'Log · GrindStuck';
  }, []);
  return (
    <article className="page">
      <h1>Activity log</h1>
      <p className="lede">{days.length} days with solves. Newest first.</p>
      <LogList days={days} today={index.today} />
    </article>
  );
}

export function LogList({ days, today }: { days: Day[]; today: string }) {
  return (
    <ol className="log">
      {days.map((d, i) => {
        const gap = i > 0 ? daysBetween(days[i - 1]!.date, d.date) : 0;
        return (
          <Fragment key={d.date}>
            {gap > 1 && <li className="gap" aria-label={`${gap} days between`}>· · · {gap} days later · · ·</li>}
            <li className="entry">
              <h2>
                <Link to={`/day/${d.date}`}>{d.date}</Link>
                <span>{formatDay(d.date, 'short').split(',')[0]} · {ago(d.date, today)} · {d.problems.length} solved</span>
              </h2>
              <ul>
                {d.problems.map((p) => (
                  <li key={p.number}>
                    <Link to={`/problem/${p.number}`}>
                      <i className="dot" style={{ background: colorFor(p.difficulty) }} />
                      <span className="num">{p.number}</span>
                      <span className="ttl">{p.title}</span>
                      <span className="info">{[p.difficulty, p.langName, p.runtime].filter(Boolean).join(' · ')}</span>
                    </Link>
                  </li>
                ))}
              </ul>
            </li>
          </Fragment>
        );
      })}
    </ol>
  );
}

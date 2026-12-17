import { useEffect } from 'react';
import { Navigate, useSearchParams } from 'react-router';
import { byDate, countMix, solvedDays, streaks, useIndex } from '../data';
import { DayList } from '../log/DayList';
import { Heatmap } from '../log/Heatmap';
import { Solved } from '../log/Solved';

const valid = (d: string | null): d is string => !!d && /^\d{4}-\d{2}-\d{2}$/.test(d) && !Number.isNaN(Date.parse(d));
const SINCE = new Intl.DateTimeFormat('en-US', { month: 'short', year: 'numeric', timeZone: 'UTC' });

/**
 * The home page, laid out like a LeetCode profile: solved counts and the picked day's
 * questions on top, in a row of fixed height, and the month-by-month heatmap as the base.
 * The picked date lives in ?date= and defaults to the latest day with a solve.
 */
export function LogPage() {
  const index = useIndex();
  const map = byDate(index);
  const days = solvedDays(index); // newest first
  const [params, setParams] = useSearchParams();
  const latest = days[0]?.date ?? index.today;
  const first = days.at(-1)?.date ?? index.today;
  const asked = params.get('date');
  const date = valid(asked) ? asked : latest;
  const s = streaks(index);

  useEffect(() => {
    document.title = 'GrindStuck';
  }, []);

  const pick = (d: string) => setParams({ date: d }, { replace: true, preventScrollReset: true });

  return (
    <article className="page wide log">
      <div className="log-top">
        <section className="panel" aria-label="Problems solved">
          <Solved mix={countMix(index.problems)} />
        </section>
        <DayList index={index} date={date} day={map.get(date)} />
      </div>
      <section className="panel log-base" aria-labelledby="base-h">
        <header>
          <h2 id="base-h"><b>{index.problems.length}</b> problems since {SINCE.format(new Date(`${first}T00:00:00Z`))}</h2>
          <p><span>Total active days: <b>{s.active}</b></span><span>Max streak: <b>{s.longest}</b></span><span>Current streak: <b>{s.current}</b></span></p>
        </header>
        <Heatmap byDate={map} first={first} today={index.today} selected={date} onPick={pick} />
      </section>
    </article>
  );
}

/** Old /log links land here, on the same date. */
export function LogRedirect() {
  const [params] = useSearchParams();
  const date = params.get('date');
  return <Navigate to={date ? `/?date=${date}` : '/'} replace />;
}

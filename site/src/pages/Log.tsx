import { useEffect } from 'react';
import { Navigate, useSearchParams } from 'react-router';
import { byDate, countMix, solvedDays, useIndex } from '../data';
import { DayList } from '../log/DayList';
import { Heatmap } from '../log/Heatmap';
import { Learning } from '../log/Learning';
import { Milestones } from '../log/Milestones';
import { Solved } from '../log/Solved';
import { Trends } from '../log/Trends';

const valid = (d: string | null): d is string => !!d && /^\d{4}-\d{2}-\d{2}$/.test(d) && !Number.isNaN(Date.parse(d));
const SINCE = new Intl.DateTimeFormat('en-US', { month: 'short', year: 'numeric', timeZone: 'UTC' });

/**
 * The home page: milestones, then the solved counts beside the picked day's questions,
 * the month-by-month heatmap, and what the problems say about topics and difficulty over time.
 * Everything comes from the same index; the picked date lives in ?date=.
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

  useEffect(() => {
    document.title = 'GrindStuck';
  }, []);

  const pick = (d: string) => setParams({ date: d }, { replace: true, preventScrollReset: true });

  return (
    <article className="page wide log">
      <Milestones index={index} />
      <div className="log-top">
        <section className="panel solved-panel" aria-label="Problems solved">
          <Solved mix={countMix(index.problems)} />
        </section>
        <DayList index={index} date={date} day={map.get(date)} />
      </div>
      <section className="panel log-base" aria-labelledby="base-h">
        <header className="sec-head">
          <h2 id="base-h">Activity</h2>
          <p><b>{index.problems.length}</b> problems on <b>{days.length}</b> days since {SINCE.format(new Date(`${first}T00:00:00Z`))}</p>
        </header>
        <Heatmap byDate={map} first={first} today={index.today} timeZone={index.timeZone} selected={date} onPick={pick} />
      </section>
      <div className="log-insights">
        <Learning index={index} />
        <Trends index={index} />
      </div>
    </article>
  );
}

/** Old /log links land here, on the same date. */
export function LogRedirect() {
  const [params] = useSearchParams();
  const date = params.get('date');
  return <Navigate to={date ? `/?date=${date}` : '/'} replace />;
}

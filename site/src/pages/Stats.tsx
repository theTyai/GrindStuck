import { useEffect } from 'react';
import { DIFFICULTIES, colorFor, constellations, solvedDays, streaks, useIndex } from '../data';
import { Mix } from './Techniques';

export function StatsPage() {
  const index = useIndex();
  const s = streaks(index);
  const ps = index.problems;
  useEffect(() => {
    document.title = 'Stats · GrindStuck';
  }, []);

  const langs = new Map<string, number>();
  for (const p of ps) langs.set(p.langName, (langs.get(p.langName) ?? 0) + 1);
  const months = new Map<string, number>();
  for (const d of solvedDays(index)) months.set(d.date.slice(0, 7), (months.get(d.date.slice(0, 7)) ?? 0) + d.problems.length);
  const best = [...months].sort((a, b) => b[1] - a[1] || b[0].localeCompare(a[0]))[0];
  const monthName = (m: string) => new Date(`${m}-15T00:00:00Z`).toLocaleDateString('en-GB', { month: 'long', year: 'numeric', timeZone: 'UTC' });
  const plural = (n: number, w: string) => `${w}${n === 1 ? '' : 's'}`;

  return (
    <article className="page">
      <h1>Stats</h1>
      <p className="lede">Days counted in {index.timeZone.replace('_', ' ')} time. Updated {new Date(index.generatedAt).toLocaleString('en-GB', { dateStyle: 'medium', timeStyle: 'short' })}.</p>
      <dl className="big">
        <div><dt>Problems</dt><dd>{ps.length}</dd></div>
        <div><dt>Constellations</dt><dd>{constellations(index).length}</dd></div>
        <div><dt>Days with solves</dt><dd>{s.active}</dd></div>
        <div><dt>Current streak</dt><dd>{s.current}<small>{plural(s.current, 'day')}</small></dd></div>
        <div><dt>Longest streak</dt><dd>{s.longest}<small>{plural(s.longest, 'day')}</small></dd></div>
        {best && <div><dt>Best month</dt><dd>{best[1]}<small>{monthName(best[0])}</small></dd></div>}
      </dl>

      <h2 className="sub">Difficulty</h2>
      <Mix problems={ps} />
      <ul className="legend">
        {DIFFICULTIES.map((d) => (
          <li key={d}><i className="swatch" style={{ background: colorFor(d) }} />{d} <b>{ps.filter((p) => p.difficulty === d).length}</b></li>
        ))}
      </ul>

      <h2 className="sub">Languages</h2>
      <table className="tbl">
        <tbody>
          {[...langs].sort((a, b) => b[1] - a[1]).map(([l, n]) => <tr key={l}><th scope="row">{l}</th><td>{n}</td></tr>)}
        </tbody>
      </table>
    </article>
  );
}

import { MONTH_LONG, monthDate, monthTotals, streaks, type Index } from '../data';

/** The headline numbers, as a quiet row of figures. */
export function Milestones({ index }: { index: Index }) {
  const s = streaks(index);
  const months = monthTotals(index);
  const best = months.reduce((a, b) => (b.total > a.total ? b : a), months[0]!);
  const hard = index.problems.filter((p) => p.difficulty === 'Hard').length;
  const items: [string, string, string?][] = [
    ['Problems solved', String(index.problems.length)],
    ['Longest streak', `${s.longest}`, s.longest === 1 ? 'day' : 'days'],
    ['Current streak', `${s.current}`, s.current === 1 ? 'day' : 'days'],
    ['Active days', String(s.active)],
    ['Hard solved', String(hard)],
    ['Most productive month', best ? MONTH_LONG.format(monthDate(best.month)) : '—', best ? `${best.total} solved` : undefined],
  ];
  return (
    <section className="milestones" aria-label="Milestones">
      {items.map(([label, value, unit]) => (
        <div key={label} className="ms">
          <span className="ms-label">{label}</span>
          <b className={label.startsWith('Most') ? 'ms-value small' : 'ms-value'}>{value}</b>
          {unit && <span className="ms-unit">{unit}</span>}
        </div>
      ))}
    </section>
  );
}

import { useEffect } from 'react';
import { Link, useLocation } from 'react-router';
import { ProblemList } from '../components/bits';
import { DIFFICULTIES, colorFor, constellations, familyId, useIndex, type Problem } from '../data';

export function Mix({ problems }: { problems: Problem[] }) {
  const total = problems.length || 1;
  return (
    <div className="mix" role="img" aria-label={DIFFICULTIES.map((d) => `${problems.filter((p) => p.difficulty === d).length} ${d}`).join(', ')}>
      {DIFFICULTIES.map((d) => {
        const n = problems.filter((p) => p.difficulty === d).length;
        return n ? <i key={d} style={{ width: `${(n / total) * 100}%`, background: colorFor(d) }} /> : null;
      })}
    </div>
  );
}

const split = (ps: Problem[]) => DIFFICULTIES.map((d) => [d, ps.filter((p) => p.difficulty === d).length] as const).filter(([, n]) => n);

/** The constellation index: every technique, what's in it, and how hard. */
export function TechniquesPage() {
  const index = useIndex();
  const { hash } = useLocation();
  const groups = constellations(index);
  useEffect(() => {
    document.title = 'Constellations · GrindStuck';
    if (hash) document.getElementById(hash.slice(1))?.scrollIntoView();
  }, [hash]);

  return (
    <article className="page">
      <h1>Constellations</h1>
      <p className="lede">Each problem sits in the constellation of its most specific technique. {groups.length} constellations, {index.problems.length} problems.</p>
      <nav className="toc" aria-label="Constellations">
        {groups.map((g) => (
          <a key={g.name} href={`#/techniques#${familyId(g.name)}`} onClick={(e) => { e.preventDefault(); document.getElementById(familyId(g.name))?.scrollIntoView(); }}>
            {g.name} <span>{g.problems.length}</span>
          </a>
        ))}
      </nav>
      {groups.map((g) => {
        const tags = new Map<string, number>();
        for (const p of g.problems) for (const t of p.topics) tags.set(t, (tags.get(t) ?? 0) + 1);
        return (
          <section key={g.name} id={familyId(g.name)} className="topic" aria-labelledby={`${familyId(g.name)}-h`}>
            <h2 id={`${familyId(g.name)}-h`}>{g.name} <span className="count">{g.problems.length}</span></h2>
            <Mix problems={g.problems} />
            <p className="split">
              {split(g.problems).map(([d, n]) => <span key={d}><i className="swatch" style={{ background: colorFor(d) }} />{n} {d}</span>)}
              <Link to={`/?star=${g.problems[0]!.number}`}>See it in the sky</Link>
            </p>
            <p className="also">Also uses: {[...tags].sort((a, b) => b[1] - a[1]).slice(0, 6).map(([t]) => t).join(', ')}</p>
            <ProblemList problems={g.problems} />
          </section>
        );
      })}
    </article>
  );
}

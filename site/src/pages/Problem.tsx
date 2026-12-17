import { useEffect } from 'react';
import { Link, useParams } from 'react-router';
import { CodeBlock, Stats, Swatch } from '../components/bits';
import { familyId, familyOf, familyOfTopic, formatDay, githubFolder, useIndex } from '../data';

export function ProblemPage() {
  const index = useIndex();
  const n = Number(useParams().number);
  const p = index.problems.find((x) => x.number === n);
  useEffect(() => {
    document.title = p ? `${p.number}. ${p.title} · GrindStuck` : 'GrindStuck';
  }, [p]);
  if (!p) return <p className="page">Problem {n} isn't in the repo. <Link to="/">Back to the galaxy</Link></p>;
  const gh = githubFolder(index, p);

  return (
    <article className="page">
      <p className="crumbs"><Link to={`/techniques#${familyId(familyOf(p))}`}>{familyOf(p)}</Link> / #{p.number}</p>
      <h1><Swatch difficulty={p.difficulty} />{p.number}. {p.title}</h1>
      <p className="lede">
        <span className="diff">{p.difficulty}</span>
        {p.topics.map((t) => <Link key={t} className="tag" to={`/techniques#${familyId(familyOfTopic(t))}`}>{t}</Link>)}
      </p>
      <p className="links">
        <a href={p.url} target="_blank" rel="noreferrer">Open on LeetCode</a>
        {gh && <a href={gh} target="_blank" rel="noreferrer">Folder on GitHub</a>}
        <Link to={`/?star=${p.number}`}>Show in the galaxy</Link>
      </p>
      <Stats p={p} />
      <h2 className="sub">Solved on</h2>
      <ul className="days">
        {[...p.days].reverse().map((d) => <li key={d}><Link to={`/day/${d}`}>{formatDay(d, 'short')}</Link></li>)}
      </ul>
      <h2 className="sub">Latest accepted solution</h2>
      <CodeBlock number={p.number} />
    </article>
  );
}

import { lazy, Suspense, useEffect, useMemo, useRef, useState } from 'react';
import { Link, useNavigate, useSearchParams } from 'react-router';
import { Catch } from '../App';
import { ProblemLink, Swatch } from '../components/bits';
import { DIFFICULTIES, ago, colorFor, constellations, familyId, familyOf, formatDay, hasWebGL, solvedDays, useIndex, useReducedMotion, type Index, type Problem } from '../data';
import { layoutGalaxy } from '../three/layout';
import { Mix } from './Techniques';

const Galaxy = lazy(() => import('../three/Galaxy'));

export function HomePage() {
  const index = useIndex();
  const [params, setParams] = useSearchParams();
  const webgl = useMemo(hasWebGL, []);
  useEffect(() => {
    document.title = 'GrindStuck · a galaxy of solved problems';
  }, []);
  if (params.get('view') === 'grid' || !webgl) return <TopicGrid index={index} webgl={webgl} onGalaxy={() => setParams({})} />;
  return (
    <Catch fallback={<TopicGrid index={index} webgl={false} onGalaxy={() => {}} />}>
      <Sky index={index} />
    </Catch>
  );
}

function Sky({ index }: { index: Index }) {
  const navigate = useNavigate();
  const [params, setParams] = useSearchParams();
  const reduced = useReducedMotion();
  const groups = constellations(index);
  const layout = useMemo(() => layoutGalaxy(groups), [groups]);
  const labels = useRef<(HTMLElement | null)[]>([]);
  const starParam = Number(params.get('star')) || null;
  const [selected, setSelected] = useState<number | null>(layout.byNumber.has(starParam ?? -1) ? starParam : null);
  const [flight, setFlight] = useState<{ to: number | 'home'; n: number }>({ to: selected ?? 'home', n: 0 });
  const [hover, setHover] = useState<{ p: Problem; x: number; y: number } | null>(null);
  const [query, setQuery] = useState('');

  const select = (n: number | null) => {
    setSelected(n);
    setFlight((f) => ({ to: n ?? 'home', n: f.n + 1 }));
    setParams(n ? { star: String(n) } : {}, { replace: true });
  };
  const current = selected === null ? null : layout.byNumber.get(selected)?.p ?? null;

  const days = solvedDays(index);
  const todays = days[0]?.date === index.today ? days[0] : null;
  const last = days[0];
  const ps = index.problems;

  const q = query.trim().toLowerCase().replace(/^#/, '');
  const results = q
    ? ps.filter((p) => String(p.number) === q || p.title.toLowerCase().includes(q) || p.slug.includes(q.replace(/\s+/g, '-'))).slice(0, 7)
    : [];

  return (
    <div className="sky">
      <div className="canvas">
        <Suspense fallback={<p className="loading">Mapping the sky…</p>}>
          <Galaxy
            layout={layout}
            today={index.today}
            selected={selected}
            flight={flight}
            reduced={reduced}
            labels={labels}
            onHover={setHover}
            onPick={(p) => (p.number === selected ? navigate(`/problem/${p.number}`) : select(p.number))}
          />
        </Suspense>
        <div className="labels" aria-hidden="true">
          {layout.centers.map((c, i) => (
            <span key={c.name} ref={(el) => { labels.current[i] = el; }}>{c.name} <b>{groups[i]!.problems.length}</b></span>
          ))}
        </div>
        {hover && (
          <div className="tip" style={{ left: hover.x, top: hover.y }} aria-hidden="true">
            <span className="tip-n" style={{ color: colorFor(hover.p.difficulty) }}>#{hover.p.number} · {hover.p.difficulty}</span>
            <b>{hover.p.title}</b>
          </div>
        )}
        <p className="controls" aria-hidden="true">Drag to orbit · scroll to zoom · click a star</p>
      </div>

      <aside className="hud" aria-label="Overview">
        <form className="search" role="search" onSubmit={(e) => { e.preventDefault(); if (results[0]) { select(results[0].number); setQuery(''); } }}>
          <label htmlFor="find" className="sr">Find a problem</label>
          <input
            id="find"
            value={query}
            onChange={(e) => setQuery(e.target.value)}
            onKeyDown={(e) => e.key === 'Escape' && setQuery('')}
            placeholder="Find a problem: 726 or atoms"
            autoComplete="off"
            spellCheck={false}
          />
          {q && (
            <ul className="results" role="listbox" aria-label="Matches">
              {results.length ? results.map((p) => (
                <li key={p.number}>
                  <button type="button" onClick={() => { select(p.number); setQuery(''); }}>
                    <Swatch difficulty={p.difficulty} /><span className="num">{p.number}</span><span className="ttl">{p.title}</span>
                  </button>
                </li>
              )) : <li className="none">No match</li>}
            </ul>
          )}
        </form>

        {current ? (
          <section className="card" aria-labelledby="sel">
            <p className="eyebrow" style={{ color: colorFor(current.difficulty) }}>#{current.number} · {current.difficulty}</p>
            <h2 id="sel">{current.title}</h2>
            <p className="meta">
              <Link to={`/techniques#${familyId(familyOf(current))}`}>{familyOf(current)}</Link>
              {current.runtime && <> · {current.runtime}</>} · {current.langName}
            </p>
            <div className="row">
              <Link className="go" to={`/problem/${current.number}`}>Open problem →</Link>
              <button type="button" className="ghost" onClick={() => select(null)}>Whole sky</button>
            </div>
          </section>
        ) : (
          <section className="card latest" aria-labelledby="latest">
            <p className="eyebrow">{todays ? 'Today' : 'Last solve'}</p>
            <h2 id="latest">
              {todays ? `${todays.problems.length} solved` : last ? `${formatDay(last.date, 'short')}` : 'Nothing yet'}
              {!todays && last && <small> · {ago(last.date, index.today)}</small>}
            </h2>
            {last && (
              <ul className="plist compact">
                {last.problems.slice(0, 5).map((p) => (
                  <li key={p.number}><button type="button" className="plink" onClick={() => select(p.number)}><Swatch difficulty={p.difficulty} /><span className="num">{p.number}</span><span className="ttl">{p.title}</span></button></li>
                ))}
              </ul>
            )}
          </section>
        )}

        <section className="totals" aria-label="Totals">
          <p><b>{ps.length}</b> problems in <b>{groups.length}</b> constellations</p>
          <Mix problems={ps} />
          <ul>
            {DIFFICULTIES.map((d) => (
              <li key={d}><Swatch difficulty={d} />{d}<b>{ps.filter((p) => p.difficulty === d).length}</b></li>
            ))}
          </ul>
        </section>
        <p className="alt"><Link to="/?view=grid">Grid view</Link> · <Link to="/log">Activity log</Link></p>
      </aside>
    </div>
  );
}

/** For browsers without WebGL, and anyone who prefers a flat map. */
export function TopicGrid({ index, webgl, onGalaxy }: { index: Index; webgl: boolean; onGalaxy: () => void }) {
  const groups = constellations(index);
  return (
    <article className="page wide">
      <h1>{index.problems.length} problems, {groups.length} constellations</h1>
      <p className="lede">
        {webgl ? <button type="button" className="linkish" onClick={onGalaxy}>Back to the galaxy</button> : 'The galaxy needs WebGL, which this browser has turned off. Here is the same map, flat.'}
      </p>
      <div className="grid">
        {groups.map((g) => (
          <section key={g.name} className="tile" aria-labelledby={`${familyId(g.name)}-g`}>
            <h2 id={`${familyId(g.name)}-g`}><Link to={`/techniques#${familyId(g.name)}`}>{g.name}</Link> <span className="count">{g.problems.length}</span></h2>
            <Mix problems={g.problems} />
            <ul className="plist compact">
              {g.problems.slice(0, 8).map((p) => <li key={p.number}><ProblemLink p={p} /></li>)}
            </ul>
            {g.problems.length > 8 && <Link className="more" to={`/techniques#${familyId(g.name)}`}>All {g.problems.length} →</Link>}
          </section>
        ))}
      </div>
    </article>
  );
}

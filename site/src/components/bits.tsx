import { Suspense, useState } from 'react';
import { Link } from 'react-router';
import { colorFor, useCode, type Difficulty, type Problem } from '../data';

export const Swatch = ({ difficulty }: { difficulty: Difficulty }) => (
  <i className="swatch" style={{ background: colorFor(difficulty) }} title={difficulty} />
);

export function ProblemLink({ p }: { p: Problem }) {
  return (
    <Link className="plink" to={`/problem/${p.number}`}>
      <Swatch difficulty={p.difficulty} />
      <span className="num">{p.number}</span>
      <span className="ttl">{p.title}</span>
      <span className="sr">({p.difficulty})</span>
    </Link>
  );
}

export function ProblemList({ problems }: { problems: Problem[] }) {
  return (
    <ul className="plist">
      {problems.map((p) => (
        <li key={p.number}><ProblemLink p={p} /></li>
      ))}
    </ul>
  );
}

const pct = (n: number | null) => (n === null ? null : `beats ${Math.round(n * 10) / 10}%`);

export function Stats({ p }: { p: Problem }) {
  const rows: [string, string | null, string | null][] = [
    ['Runtime', p.runtime, pct(p.runtimeBeats)],
    ['Memory', p.memory, pct(p.memoryBeats)],
    ['Language', p.langName, null],
    ['Lines', String(p.lines), `nesting up to ${p.maxDepth}`],
    ['Acceptance', p.acceptance === null ? null : `${p.acceptance}%`, 'on LeetCode'],
  ];
  return (
    <dl className="stats">
      {rows.filter((r) => r[1]).map(([k, v, note]) => (
        <div key={k}>
          <dt>{k}</dt>
          <dd>{v}{note && <small>{note}</small>}</dd>
        </div>
      ))}
    </dl>
  );
}

function CodeInner({ number }: { number: number }) {
  const { html, code } = useCode(number);
  const [copied, setCopied] = useState(false);
  return (
    <div className="code">
      <button
        type="button"
        className="copy"
        onClick={() => void navigator.clipboard.writeText(code).then(() => { setCopied(true); setTimeout(() => setCopied(false), 1500); })}
      >
        {copied ? 'Copied' : 'Copy'}
      </button>
      {/* Generated at build time by Shiki from the repo's own solution files. */}
      <div dangerouslySetInnerHTML={{ __html: html }} />
    </div>
  );
}

export const CodeBlock = ({ number }: { number: number }) => (
  <Suspense fallback={<p className="loading">Loading code…</p>}>
    <CodeInner number={number} />
  </Suspense>
);

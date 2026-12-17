import { Component, Suspense, useEffect, type ReactNode } from 'react';
import { HashRouter, NavLink, Route, Routes, useLocation } from 'react-router';
import { DayPage } from './pages/Day';
import { ProblemPage } from './pages/Problem';
import { HomePage } from './pages/Home';
import { LogPage } from './pages/Log';
import { StatsPage } from './pages/Stats';
import { TechniquesPage } from './pages/Techniques';

/** HashRouter, so every page works on GitHub Pages without server rewrites. */
export function App() {
  return (
    <HashRouter>
      <Shell />
    </HashRouter>
  );
}

function Shell() {
  const { pathname, search } = useLocation();
  const home = pathname === '/' && !search.includes('view=grid');
  useEffect(() => {
    if (pathname !== '/') window.scrollTo(0, 0);
  }, [pathname]);
  return (
    <div className={home ? 'shell full' : 'shell'}>
      <a className="skip" href="#main">Skip to content</a>
      <header className="top">
        <NavLink to="/" className="brand" end>
          <span className="mark" aria-hidden="true"><i /><i /><i /></span>GrindStuck
        </NavLink>
        <nav aria-label="Pages">
          <NavLink to="/" end>Galaxy</NavLink>
          <NavLink to="/log">Log</NavLink>
          <NavLink to="/techniques">Constellations</NavLink>
          <NavLink to="/stats">Stats</NavLink>
        </nav>
      </header>
      <main id="main">
        <Catch>
          <Suspense fallback={<p className="loading">Loading…</p>}>
            <Routes>
              <Route path="/" element={<HomePage />} />
              <Route path="/log" element={<LogPage />} />
              <Route path="/day/:date" element={<DayPage />} />
              <Route path="/problem/:number" element={<ProblemPage />} />
              <Route path="/techniques" element={<TechniquesPage />} />
              <Route path="/stats" element={<StatsPage />} />
              <Route path="*" element={<p className="page">Nothing here. <NavLink to="/">Back to the galaxy</NavLink></p>} />
            </Routes>
          </Suspense>
        </Catch>
      </main>
    </div>
  );
}

export class Catch extends Component<{ children: ReactNode; fallback?: ReactNode }, { error: Error | null }> {
  state = { error: null as Error | null };
  static getDerivedStateFromError(error: Error) {
    return { error };
  }
  componentDidCatch(error: Error) {
    console.error('GrindStuck: showing the fallback because', error);
  }
  render() {
    if (!this.state.error) return this.props.children;
    return this.props.fallback ?? <p className="page error">Couldn't load this page: {this.state.error.message}</p>;
  }
}

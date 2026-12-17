/**
 * Topic galaxy. Every problem is a star; stars gather into constellations by
 * technique. Colour is difficulty, size is how many topics a problem touches,
 * brightness is how recently it was solved. Time is never a position, so gaps
 * between solves leave no holes.
 */
import { Canvas, useFrame, useThree, type ThreeEvent } from '@react-three/fiber';
import { useEffect, useLayoutEffect, useMemo, useRef, type RefObject } from 'react';
import {
  AdditiveBlending, BufferGeometry, Color, Float32BufferAttribute, InstancedMesh, Mesh, Object3D, SphereGeometry, Vector3,
  type PerspectiveCamera,
} from 'three';
import { colorFor, daysBetween, type Problem } from '../data';
import type { Layout, Star, Vec } from './layout';

interface Props {
  layout: Layout;
  today: string;
  selected: number | null;
  /** Bumped to fly the camera, even to the same place again. */
  flight: { to: number | 'home'; n: number };
  reduced: boolean;
  labels: RefObject<(HTMLElement | null)[]>;
  onHover: (h: { p: Problem; x: number; y: number } | null) => void;
  onPick: (p: Problem) => void;
}

export default function Galaxy(props: Props) {
  return (
    <Canvas
      dpr={[1, 2]}
      frameloop={props.reduced ? 'demand' : 'always'}
      camera={{ fov: 50, near: 0.1, far: 600, position: [0, 12, 30] }}
      gl={{ antialias: true, alpha: true }}
      aria-hidden="true"
    >
      <Sky {...props} />
    </Canvas>
  );
}

const dummy = new Object3D();

function Sky({ layout, today, selected, flight, reduced, labels, onHover, onPick }: Props) {
  const stars = useRef<InstancedMesh>(null);
  const halos = useRef<InstancedMesh>(null);
  const ring = useRef<Mesh>(null);
  const camera = useThree((s) => s.camera) as PerspectiveCamera;
  const gl = useThree((s) => s.gl);
  const invalidate = useThree((s) => s.invalidate);
  const size = useThree((s) => s.size);
  const { stars: list, centers, extent } = layout;
  // Narrow screens step back so the whole sky still fits across.
  const home = (extent * 2.1 + 6) * Math.max(1, 0.7 / (size.width / Math.max(1, size.height)));

  // Orbit state, kept out of React so dragging never re-renders.
  const orbit = useRef({ theta: 0.5, phi: 1.12, dist: home, target: new Vector3(), goal: { target: new Vector3(), dist: home }, idleSince: 0, moved: 0 });

  const fresh = useMemo(() => list.map((s, i) => (s.p.days.includes(today) ? i : -1)).filter((i) => i >= 0), [list, today]);

  useLayoutEffect(() => {
    const m = stars.current!;
    const h = halos.current!;
    list.forEach((s, i) => {
      const age = s.p.solvedAt ? daysBetween(s.p.solvedAt.slice(0, 10), today) : 365;
      const glow = 0.5 + 0.5 * Math.exp(-age / 45);
      const c = new Color(colorFor(s.p.difficulty));
      dummy.position.copy(s.pos);
      dummy.scale.setScalar(s.size);
      dummy.updateMatrix();
      m.setMatrixAt(i, dummy.matrix);
      m.setColorAt(i, c.clone().multiplyScalar(glow));
      dummy.scale.setScalar(s.size * 2.2);
      dummy.updateMatrix();
      h.setMatrixAt(i, dummy.matrix);
      h.setColorAt(i, c.clone().multiplyScalar(0.1 * glow));
    });
    m.count = h.count = list.length;
    m.instanceMatrix.needsUpdate = h.instanceMatrix.needsUpdate = true;
    if (m.instanceColor) m.instanceColor.needsUpdate = true;
    if (h.instanceColor) h.instanceColor.needsUpdate = true;
    m.computeBoundingSphere();
    invalidate();
  }, [list, today, invalidate]);

  const lines = useMemo(() => linesFor(layout), [layout]);
  const backdrop = useMemo(() => {
    const g = new BufferGeometry();
    const pts: number[] = [];
    let seed = 7;
    const rnd = () => ((seed = (seed * 16807) % 2147483647) / 2147483647);
    for (let i = 0; i < 1600; i++) {
      const u = rnd() * 2 - 1;
      const t = rnd() * Math.PI * 2;
      const r = 140 + rnd() * 120;
      pts.push(Math.sqrt(1 - u * u) * Math.cos(t) * r, u * r, Math.sqrt(1 - u * u) * Math.sin(t) * r);
    }
    g.setAttribute('position', new Float32BufferAttribute(pts, 3));
    return g;
  }, []);

  // Flights: to a star, or back to the whole sky.
  useEffect(() => {
    const o = orbit.current;
    if (flight.to === 'home') {
      o.goal.target.set(0, 0, 0);
      o.goal.dist = home;
    } else {
      const s = layout.byNumber.get(flight.to);
      if (s) {
        o.goal.target.copy(s.pos);
        o.goal.dist = Math.max(10, layout.centers[s.cluster]!.radius * 7);
      }
    }
    o.idleSince = performance.now();
    if (reduced) {
      o.target.copy(o.goal.target);
      o.dist = o.goal.dist;
    }
    invalidate();
  }, [flight, layout, home, reduced, invalidate]);

  // Drag to orbit, wheel or pinch to zoom.
  useEffect(() => {
    const el = gl.domElement;
    const o = orbit.current;
    const pointers = new Map<number, { x: number; y: number }>();
    let pinch = 0;
    const down = (e: PointerEvent) => {
      pointers.set(e.pointerId, { x: e.clientX, y: e.clientY });
      o.moved = 0;
      el.setPointerCapture(e.pointerId);
    };
    const move = (e: PointerEvent) => {
      const prev = pointers.get(e.pointerId);
      if (!prev) return;
      const dx = e.clientX - prev.x;
      const dy = e.clientY - prev.y;
      pointers.set(e.pointerId, { x: e.clientX, y: e.clientY });
      o.moved += Math.abs(dx) + Math.abs(dy);
      if (pointers.size === 2) {
        const [a, b] = [...pointers.values()] as [{ x: number; y: number }, { x: number; y: number }];
        const d = Math.hypot(a.x - b.x, a.y - b.y);
        if (pinch) o.goal.dist = clampDist(o.goal.dist * (pinch / d), home);
        pinch = d;
      } else {
        o.theta -= dx * 0.005;
        o.phi = Math.min(2.8, Math.max(0.25, o.phi - dy * 0.005));
      }
      o.idleSince = performance.now();
      invalidate();
    };
    const up = (e: PointerEvent) => {
      pointers.delete(e.pointerId);
      pinch = 0;
    };
    const wheel = (e: WheelEvent) => {
      e.preventDefault();
      o.goal.dist = clampDist(o.goal.dist * Math.exp(e.deltaY * (e.ctrlKey ? 0.01 : 0.0012)), home);
      o.idleSince = performance.now();
      invalidate();
    };
    el.addEventListener('pointerdown', down);
    el.addEventListener('pointermove', move);
    el.addEventListener('pointerup', up);
    el.addEventListener('pointercancel', up);
    el.addEventListener('wheel', wheel, { passive: false });
    return () => {
      el.removeEventListener('pointerdown', down);
      el.removeEventListener('pointermove', move);
      el.removeEventListener('pointerup', up);
      el.removeEventListener('pointercancel', up);
      el.removeEventListener('wheel', wheel);
    };
  }, [gl, home, invalidate]);

  const v = useMemo(() => new Vector3(), []);
  useFrame((state, dt) => {
    const o = orbit.current;
    const k = reduced ? 1 : Math.min(1, dt * 3.2);
    o.target.lerp(o.goal.target, k);
    o.dist += (o.goal.dist - o.dist) * k;
    // A slow drift when nobody is touching it.
    if (!reduced && performance.now() - o.idleSince > 6000) o.theta += dt * 0.025;
    camera.position.set(
      o.target.x + o.dist * Math.sin(o.phi) * Math.sin(o.theta),
      o.target.y + o.dist * Math.cos(o.phi),
      o.target.z + o.dist * Math.sin(o.phi) * Math.cos(o.theta),
    );
    camera.lookAt(o.target);

    // Today's stars pulse.
    const h = halos.current;
    if (h && fresh.length) {
      const beat = reduced ? 1.35 : 1.25 + 0.45 * Math.sin(state.clock.elapsedTime * 2.6);
      for (const i of fresh) {
        const s = list[i]!;
        dummy.position.copy(s.pos);
        dummy.scale.setScalar(s.size * 2.2 * beat * 1.5);
        dummy.updateMatrix();
        h.setMatrixAt(i, dummy.matrix);
      }
      h.instanceMatrix.needsUpdate = true;
    }

    if (ring.current) {
      const s = selected === null ? undefined : layout.byNumber.get(selected);
      ring.current.visible = Boolean(s);
      if (s) {
        ring.current.position.copy(s.pos);
        ring.current.quaternion.copy(camera.quaternion);
        ring.current.scale.setScalar(s.size * 2.4);
      }
    }

    // Constellation names follow their clusters on screen.
    const els = labels.current;
    centers.forEach((c, i) => {
      const el = els?.[i];
      if (!el) return;
      v.copy(c.pos).setY(c.pos.y + c.radius * 0.85 + 0.4).project(camera);
      const hidden = v.z > 1;
      el.style.transform = `translate(-50%, -100%) translate(${((v.x + 1) / 2) * size.width}px, ${((1 - v.y) / 2) * size.height}px)`;
      const near = camera.position.distanceTo(v.set(c.pos.x, c.pos.y, c.pos.z));
      el.style.opacity = hidden ? '0' : String(Math.max(0.25, Math.min(1, 1.4 - near / (home * 1.4))));
    });
  });

  const point = (e: ThreeEvent<PointerEvent>) => {
    e.stopPropagation();
    const s = e.instanceId === undefined ? undefined : list[e.instanceId];
    if (!s) return;
    document.body.style.cursor = 'pointer';
    const r = gl.domElement.getBoundingClientRect();
    onHover({ p: s.p, x: e.nativeEvent.clientX - r.left, y: e.nativeEvent.clientY - r.top });
  };

  const capacity = Math.max(list.length, 1);
  return (
    <>
      <points geometry={backdrop}>
        <pointsMaterial size={1.4} sizeAttenuation={false} color="#7d8db0" transparent opacity={0.55} depthWrite={false} />
      </points>
      <lineSegments geometry={lines.chain}>
        <lineBasicMaterial color="#8fa4cc" transparent opacity={0.22} depthWrite={false} />
      </lineSegments>
      <lineSegments geometry={lines.cross}>
        <lineBasicMaterial color="#8fa4cc" transparent opacity={0.07} depthWrite={false} />
      </lineSegments>
      <instancedMesh key={`h${capacity}`} ref={halos} args={[haloSphere, undefined, capacity]} raycast={() => null}>
        <meshBasicMaterial transparent depthWrite={false} blending={AdditiveBlending} />
      </instancedMesh>
      <instancedMesh
        key={`s${capacity}`}
        ref={stars}
        args={[sphere, undefined, capacity]}
        onPointerMove={point}
        onPointerOut={() => {
          document.body.style.cursor = '';
          onHover(null);
        }}
        onClick={(e) => {
          e.stopPropagation();
          if (orbit.current.moved > 6 || e.instanceId === undefined) return;
          const s = list[e.instanceId];
          if (s) onPick(s.p);
        }}
      >
        <meshBasicMaterial />
      </instancedMesh>
      <mesh ref={ring} visible={false}>
        <ringGeometry args={[1, 1.12, 48]} />
        <meshBasicMaterial color="#eef2f8" transparent opacity={0.9} depthWrite={false} />
      </mesh>
    </>
  );
}

const sphere = new SphereGeometry(1, 12, 8);
const haloSphere = new SphereGeometry(1, 14, 10);
const clampDist = (d: number, home: number) => Math.min(home * 1.8, Math.max(2.5, d));

/** Constellation lines join each cluster's stars in a loose chain; faint cross lines join problems that share a rarer topic. */
function linesFor({ stars }: Layout): { chain: BufferGeometry; cross: BufferGeometry } {
  const chain: number[] = [];
  const cross: number[] = [];
  const push = (arr: number[], a: Vec, b: Vec) => arr.push(a.x, a.y, a.z, b.x, b.y, b.z);
  const byCluster = new Map<number, Star[]>();
  for (const s of stars) byCluster.set(s.cluster, [...(byCluster.get(s.cluster) ?? []), s]);
  for (const group of byCluster.values()) {
    // Nearest unvisited neighbour each step: short, star-chart-like lines.
    const left = [...group];
    let at = left.shift();
    while (at && left.length) {
      let best = 0;
      let bestD = Infinity;
      left.forEach((s, i) => {
        const d = (s.pos.x - at!.pos.x) ** 2 + (s.pos.y - at!.pos.y) ** 2 + (s.pos.z - at!.pos.z) ** 2;
        if (d < bestD) [best, bestD] = [i, d];
      });
      const next = left.splice(best, 1)[0]!;
      push(chain, at.pos, next.pos);
      at = next;
    }
  }
  const byTopic = new Map<string, Star[]>();
  for (const s of stars) for (const t of s.p.topics) byTopic.set(t, [...(byTopic.get(t) ?? []), s]);
  const limit = Math.max(4, stars.length / 4);
  const links = new Map<Star, number>();
  for (const group of byTopic.values()) {
    if (group.length < 2 || group.length > limit) continue;
    for (let i = 1; i < group.length; i++) {
      const a = group[i - 1]!;
      const b = group[i]!;
      if (a.cluster === b.cluster || (links.get(a) ?? 0) >= 2 || (links.get(b) ?? 0) >= 2) continue;
      push(cross, a.pos, b.pos);
      links.set(a, (links.get(a) ?? 0) + 1);
      links.set(b, (links.get(b) ?? 0) + 1);
    }
  }
  const geo = (arr: number[]) => {
    const g = new BufferGeometry();
    g.setAttribute('position', new Float32BufferAttribute(arr, 3));
    return g;
  };
  return { chain: geo(chain), cross: geo(cross) };
}

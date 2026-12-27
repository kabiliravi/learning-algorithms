// Flow decomposition: every (s,t)-flow is a sum of at most E path flows and cycle flows
// (Erickson, Algorithms, Section 10.5).
// Usage: node main.js   -- decomposes a built-in feasible flow (s = 0, t = 5) that contains a cycle.

const N = 6, S = 0, T = 5;
const FLOW = [[0, 1, 5], [0, 2, 3], [1, 2, 1], [1, 3, 4], [2, 4, 6], [3, 2, 2], [3, 5, 6], [4, 3, 4], [4, 5, 2]];
const f = Array.from({ length: N }, () => new Array(N).fill(0));
for (const [u, v, x] of FLOW) f[u][v] = x;
const out = (v) => f[v].reduce((a, b) => a + b, 0);
console.log(`Decomposing a flow of value ${out(S)} on ${FLOW.length} edges (s=${S}, t=${T})`);
let pieces = 0;
for (;;) {
  let start = S;
  if (out(S) === 0) {
    start = -1;
    for (let v = 0; v < N && start === -1; v++) if (out(v) > 0) start = v;
    if (start === -1) break;
  }
  let walk = [start], kind = null;
  const pos = new Map([[start, 0]]);
  while (kind === null) {
    const u = walk[walk.length - 1];
    if (u === T && start === S) { kind = "path"; break; }
    let v = 0;
    while (f[u][v] === 0) v++; // follow any edge that carries flow
    if (pos.has(v)) { walk = [...walk.slice(pos.get(v)), v]; kind = "cycle"; } // closed a directed cycle
    else { pos.set(v, walk.length); walk.push(v); }
  }
  let b = Infinity;
  for (let i = 0; i + 1 < walk.length; i++) b = Math.min(b, f[walk[i]][walk[i + 1]]);
  for (let i = 0; i + 1 < walk.length; i++) f[walk[i]][walk[i + 1]] -= b;
  pieces++;
  console.log(`  ${kind.padEnd(5)} ${walk.join(" -> ")} carries ${b}`);
}
console.log(`${pieces} pieces (at most E = ${FLOW.length}); each removal zeroes at least one edge`);

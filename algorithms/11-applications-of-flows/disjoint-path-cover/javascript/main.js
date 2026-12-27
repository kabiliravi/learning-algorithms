// Minimum disjoint path cover of a DAG via bipartite matching (Erickson, Algorithms, Section 11.5).
// Usage: node main.js   -- covers a built-in DAG with as few vertex-disjoint paths as possible.
// Split every vertex into v_out (left) and v_in (right); #paths = V - |max matching|.

const N = 8;
const EDGES = [[0, 1], [0, 2], [1, 3], [2, 3], [3, 4], [2, 5], [5, 6], [4, 7], [6, 7], [1, 5]];
function maxFlow(cap, s, t) { // Edmonds-Karp on a capacity matrix; cap becomes the residual matrix
  const n = cap.length;
  let total = 0;
  for (;;) {
    const parent = new Array(n).fill(-1);
    parent[s] = s;
    const queue = [s];
    for (let h = 0; h < queue.length; h++) {
      const u = queue[h];
      for (let v = 0; v < n; v++) if (cap[u][v] > 0 && parent[v] === -1) { parent[v] = u; queue.push(v); }
    }
    if (parent[t] === -1) return total;
    let b = Infinity;
    for (let v = t; v !== s; v = parent[v]) b = Math.min(b, cap[parent[v]][v]);
    for (let v = t; v !== s; v = parent[v]) { cap[parent[v]][v] -= b; cap[v][parent[v]] += b; }
    total += b;
  }
}
function reachable(cap, s) { // vertices reachable from s in the residual graph (the source side of a min cut)
  const reach = new Array(cap.length).fill(false), stack = [s];
  reach[s] = true;
  while (stack.length) {
    const u = stack.pop();
    for (let v = 0; v < cap.length; v++) if (cap[u][v] > 0 && !reach[v]) { reach[v] = true; stack.push(v); }
  }
  return reach;
}
const matrix = (n) => Array.from({ length: n }, () => new Array(n).fill(0));
function walk(flow, from, to) { // follow one unit of flow from "from" to "to", consuming it
  const path = [from];
  for (let u = from; u !== to;) { let v = 0; while (flow[u][v] <= 0) v++; flow[u][v]--; path.push(v); u = v; }
  return path;
}

const n = 2 * N + 2, s = 2 * N, t = 2 * N + 1; // v_out = v, v_in = N + v
const cap = matrix(n);
for (let v = 0; v < N; v++) { cap[s][v] = 1; cap[N + v][t] = 1; }
for (const [u, v] of EDGES) cap[u][N + v] = 1;
const m = maxFlow(cap, s, t);
const succ = new Array(N).fill(-1), hasPred = new Array(N).fill(false);
for (const [u, v] of EDGES) if (cap[u][N + v] === 0) { succ[u] = v; hasPred[v] = true; } // matched: v follows u
console.log(`Disjoint path cover of a DAG with V=${N}, E=${EDGES.length}`);
console.log(`maximum matching = ${m}, so minimum number of paths = V - ${m} = ${N - m}`);
for (let v = 0; v < N; v++) {
  if (hasPred[v]) continue;
  const path = [v];
  while (succ[path[path.length - 1]] !== -1) path.push(succ[path[path.length - 1]]);
  console.log(`  ${path.join(" -> ")}`);
}

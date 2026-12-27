// Vertex-disjoint paths by splitting every vertex into v_in -> v_out with capacity 1
// (Erickson, Algorithms, Section 11.2).
// Usage: node main.js   -- compares edge-disjoint and vertex-disjoint s->t paths in a built-in graph.

const N = 8, S = 0, T = 7;
const EDGES = [[0, 1], [0, 2], [0, 3], [1, 4], [2, 4], [3, 5], [4, 5], [4, 6], [5, 7], [6, 7], [4, 7]];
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

let cap = matrix(N);
for (const [u, v] of EDGES) cap[u][v] = 1;
const edgeK = maxFlow(cap, S, T);
// Split: v_in = v, v_out = v + N. Edge u->v becomes u_out -> v_in; s and t are not limited.
const big = EDGES.length + 1;
cap = matrix(2 * N);
for (let v = 0; v < N; v++) cap[v][v + N] = v === S || v === T ? big : 1;
for (const [u, v] of EDGES) cap[u + N][v] = 1;
const vertK = maxFlow(cap, S, T + N);
console.log(`Disjoint paths from ${S} to ${T} (V=${N}, E=${EDGES.length})`);
console.log(`edge-disjoint paths:   ${edgeK}`);
console.log(`vertex-disjoint paths: ${vertK} (split graph has ${2 * N} vertices)`);
const flow = matrix(N);
for (const [u, v] of EDGES) flow[u][v] = cap[u + N][v] === 0 ? 1 : 0; // u_out -> v_in is used iff residual 0
for (let i = 0; i < vertK; i++) console.log(`  ${walk(flow, S, T).join(" -> ")}`);

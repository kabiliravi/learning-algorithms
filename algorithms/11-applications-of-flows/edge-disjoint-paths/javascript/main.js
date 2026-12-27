// Edge-disjoint paths via maximum flow with unit capacities (Erickson, Algorithms, Section 11.1).
// Usage: node main.js   -- finds the maximum number of edge-disjoint s->t paths in a built-in graph.
// By Menger's theorem this also equals the minimum number of edges whose removal separates s from t.

const N = 7, S = 0, T = 6;
const EDGES = [[0, 1], [0, 2], [0, 3], [1, 2], [1, 4], [2, 4], [2, 5], [3, 5], [4, 6], [5, 6], [3, 6], [4, 5]];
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

const cap = matrix(N);
for (const [u, v] of EDGES) cap[u][v] = 1;
const k = maxFlow(cap, S, T);
const flow = matrix(N);
for (const [u, v] of EDGES) flow[u][v] = cap[u][v] === 0 ? 1 : 0; // residual 0 means the edge carries flow
console.log(`Edge-disjoint paths from ${S} to ${T} (V=${N}, E=${EDGES.length})`);
console.log(`maximum number of edge-disjoint paths = max flow = ${k}`);
for (let i = 0; i < k; i++) console.log(`  ${walk(flow, S, T).join(" -> ")}`);

// Johnson's all-pairs shortest paths: reweight with Bellman-Ford potentials, then run
// Dijkstra from every vertex (Erickson, Algorithms, Section 9.3).
// Usage: node main.js   -- runs on a built-in directed graph with negative edges.

const N = 5;
const EDGES = [[0, 1, 6], [0, 2, 7], [1, 2, 8], [1, 3, 5], [1, 4, -4], [2, 3, -3], [2, 4, 9], [3, 1, -2], [4, 0, 2], [4, 3, 7]];
const pad = (x) => String(x).padStart(5);
function show(d) {
  console.log("       " + [...Array(N).keys()].map(pad).join(""));
  d.forEach((row, u) => console.log(`  ${String(u).padStart(3)}: ` + row.map((x) => pad(x === Infinity ? "inf" : x)).join("")));
}
function potentials() { // Bellman-Ford from a new vertex q with 0-weight edges to every vertex
  const h = new Array(N).fill(0);
  for (let r = 0; r < N; r++) for (const [u, v, w] of EDGES) if (h[u] + w < h[v]) h[v] = h[u] + w;
  return EDGES.some(([u, v, w]) => h[u] + w < h[v]) ? null : h;
}
function dijkstra(s, adj) {
  const dist = new Array(N).fill(Infinity), done = new Array(N).fill(false);
  dist[s] = 0;
  for (let step = 0; step < N; step++) {
    let u = -1;
    for (let x = 0; x < N; x++) if (!done[x] && dist[x] < Infinity && (u === -1 || dist[x] < dist[u])) u = x;
    if (u === -1) break;
    done[u] = true;
    for (const [v, w] of adj[u]) if (dist[u] + w < dist[v]) dist[v] = dist[u] + w;
  }
  return dist;
}

console.log(`Johnson on V=${N}, E=${EDGES.length}`);
const h = potentials();
if (h === null) {
  console.log("negative cycle detected");
} else {
  console.log(`potentials h = [${h.join(", ")}]`);
  const adj = Array.from({ length: N }, () => []), reweighted = [];
  for (const [u, v, w] of EDGES) {
    const w2 = w + h[u] - h[v]; // w'(u->v) = h(u) + w(u->v) - h(v) >= 0
    adj[u].push([v, w2]);
    reweighted.push(`${u}->${v}:${w}=>${w2}`);
  }
  console.log("reweighted edges: " + reweighted.join(", "));
  const dist = [];
  for (let s = 0; s < N; s++) {
    const d = dijkstra(s, adj);
    dist.push(d.map((x, v) => (x === Infinity ? Infinity : x - h[s] + h[v]))); // undo the reweighting
  }
  console.log("distances:");
  show(dist);
}

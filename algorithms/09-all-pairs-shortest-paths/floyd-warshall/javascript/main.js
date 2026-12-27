// Floyd-Warshall all-pairs shortest paths (Erickson, Algorithms, Section 9.8).
// Usage: node main.js   -- runs on a built-in directed graph with negative edges.
// dist[u][v] after round r = shortest path from u to v whose intermediate vertices are all < r.

const N = 5;
const EDGES = [[0, 1, 6], [0, 2, 7], [1, 2, 8], [1, 3, 5], [1, 4, -4], [2, 3, -3], [2, 4, 9], [3, 1, -2], [4, 0, 2], [4, 3, 7]];
const pad = (x) => String(x).padStart(5);
function show(d) {
  console.log("       " + [...Array(N).keys()].map(pad).join(""));
  d.forEach((row, u) => console.log(`  ${String(u).padStart(3)}: ` + row.map((x) => pad(x === Infinity ? "inf" : x)).join("")));
}
const dist = Array.from({ length: N }, (_, u) => Array.from({ length: N }, (_, v) => (u === v ? 0 : Infinity)));
const next = Array.from({ length: N }, (_, u) => Array.from({ length: N }, (_, v) => (u === v ? v : -1))); // first hop
for (const [u, v, w] of EDGES) { dist[u][v] = w; next[u][v] = v; }
for (let r = 0; r < N; r++) // allow r as an intermediate vertex
  for (let u = 0; u < N; u++)
    for (let v = 0; v < N; v++)
      if (dist[u][r] + dist[r][v] < dist[u][v]) { dist[u][v] = dist[u][r] + dist[r][v]; next[u][v] = next[u][r]; }
console.log(`Floyd-Warshall on V=${N}, E=${EDGES.length}`);
if (dist.some((row, v) => row[v] < 0)) {
  console.log("negative cycle detected (dist[v][v] < 0)");
} else {
  show(dist);
  for (const [s, t] of [[2, 0], [3, 4]]) {
    const path = [s];
    while (path[path.length - 1] !== t) path.push(next[path[path.length - 1]][t]);
    console.log(`path ${s} ~> ${t}: ${path.join(" -> ")} (length ${dist[s][t]})`);
  }
}

// Single-source shortest paths in a DAG: relax edges in topological order
// (Erickson, Algorithms, Section 8.5). Negative edge weights are fine.
// Usage: node main.js [S]   -- source vertex S (default 0).

const N = 8;
const EDGES = [[0, 1, 5], [0, 2, 3], [1, 2, 2], [1, 3, 1], [2, 3, 7], [2, 4, 4], [2, 5, 2],
  [3, 4, -1], [3, 5, 1], [4, 5, -2], [6, 0, 1], [6, 7, 4]];
const s = process.argv[2] !== undefined ? Number(process.argv[2]) : 0;
const adj = Array.from({ length: N }, () => []);
for (const [u, v, w] of EDGES) adj[u].push([v, w]);
const seen = new Array(N).fill(false), post = [];
function dfs(v) { // topological order = reverse DFS postorder
  seen[v] = true;
  for (const [w] of adj[v]) if (!seen[w]) dfs(w);
  post.push(v);
}
for (let v = 0; v < N; v++) if (!seen[v]) dfs(v);
const order = post.reverse();
const dist = new Array(N).fill(null), pred = new Array(N).fill(-1); // null = infinity
dist[s] = 0;
for (const u of order) {
  if (dist[u] === null) continue;
  for (const [v, w] of adj[u]) if (dist[v] === null || dist[u] + w < dist[v]) { dist[v] = dist[u] + w; pred[v] = u; } // relax
}
console.log(`DAG shortest paths from ${s}; topological order [${order.join(", ")}]`);
for (let v = 0; v < N; v++) {
  if (dist[v] === null) { console.log(`  ${v}: unreachable`); continue; }
  const path = [v];
  for (let x = v; x !== s;) { x = pred[x]; path.push(x); }
  console.log(`  ${v}: dist ${String(dist[v]).padStart(2)}, path ${path.reverse().join(" -> ")}`);
}

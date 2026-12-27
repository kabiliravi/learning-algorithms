// Breadth-first search: shortest paths in an unweighted directed graph (Erickson, Algorithms, Section 8.4).
// Usage: node main.js [S]   -- source vertex S (default 0).

const N = 8;
const EDGES = [[0, 1], [0, 2], [1, 3], [2, 3], [2, 4], [3, 5], [4, 5], [5, 6], [4, 6], [6, 0]];
const s = process.argv[2] !== undefined ? Number(process.argv[2]) : 0;
const adj = Array.from({ length: N }, () => []);
for (const [u, v] of EDGES) adj[u].push(v);
const dist = new Array(N).fill(-1), pred = new Array(N).fill(-1); // -1 = infinity
dist[s] = 0;
const queue = [s];
for (let head = 0; head < queue.length; head++) {
  const u = queue[head];
  for (const v of adj[u]) if (dist[v] === -1) { dist[v] = dist[u] + 1; pred[v] = u; queue.push(v); }
}
console.log(`BFS shortest paths from ${s} (V=${N}, E=${EDGES.length})`);
for (let v = 0; v < N; v++) {
  if (dist[v] === -1) { console.log(`  ${v}: unreachable`); continue; }
  const path = [v];
  for (let x = v; x !== s;) { x = pred[x]; path.push(x); }
  console.log(`  ${v}: dist ${dist[v]}, path ${path.reverse().join(" -> ")}`);
}

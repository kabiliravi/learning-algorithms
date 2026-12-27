// Dijkstra's single-source shortest-path algorithm (Erickson, Algorithms, Section 8.6).
// Usage: node main.js [S]   -- source vertex S (default 0).
// The graph is the shared undirected sample (each edge usable in both directions, all
// weights non-negative). The priority queue is a linear scan; ties go to the smaller vertex.

const N = 7;
const EDGES = [[0, 1, 4], [0, 2, 1], [1, 2, 2], [1, 3, 5], [2, 3, 8], [2, 4, 10], [3, 4, 2], [3, 5, 6], [4, 5, 3], [5, 6, 1]];
const s = process.argv[2] !== undefined ? Number(process.argv[2]) : 0;
const adj = Array.from({ length: N }, () => []);
for (const [u, v, w] of EDGES) { adj[u].push([v, w]); adj[v].push([u, w]); }
const dist = new Array(N).fill(Infinity), pred = new Array(N).fill(-1), done = new Array(N).fill(false);
dist[s] = 0;
console.log(`Dijkstra from ${s}`);
for (let step = 0; step < N; step++) {
  let u = -1;
  for (let x = 0; x < N; x++) if (!done[x] && dist[x] < Infinity && (u === -1 || dist[x] < dist[u])) u = x; // EXTRACTMIN
  if (u === -1) break;
  done[u] = true;
  const relaxed = [];
  for (const [v, w] of adj[u]) if (dist[u] + w < dist[v]) { dist[v] = dist[u] + w; pred[v] = u; relaxed.push(`${v}:${dist[v]}`); } // relax
  console.log(`  scan ${u} (dist ${dist[u]}); relaxed ${relaxed.length ? relaxed.join(", ") : "nothing"}`);
}
console.log("shortest path tree:");
for (let v = 0; v < N; v++) {
  if (dist[v] === Infinity) { console.log(`  ${v}: unreachable`); continue; }
  const path = [v];
  for (let x = v; x !== s;) { x = pred[x]; path.push(x); }
  console.log(`  ${v}: dist ${String(dist[v]).padStart(2)}, path ${path.reverse().join(" -> ")}`);
}

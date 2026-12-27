// Graph representations: adjacency lists vs adjacency matrix (Erickson, Algorithms, Sections 5.3-5.4).
// Usage: node main.js   -- builds both structures for a sample undirected graph.

const N = 8;
const EDGES = [[0, 1], [0, 2], [1, 2], [1, 3], [2, 4], [3, 4], [3, 5], [6, 7]];

const adj = Array.from({ length: N }, () => []); // adjacency lists: O(V + E) space
const mat = Array.from({ length: N }, () => new Array(N).fill(0)); // adjacency matrix: O(V^2) space
for (const [u, v] of EDGES) {
  adj[u].push(v); adj[v].push(u);
  mat[u][v] = mat[v][u] = 1;
}
adj.forEach((l) => l.sort((a, b) => a - b));
console.log(`Undirected graph with V=${N}, E=${EDGES.length}`);
console.log("adjacency lists:");
adj.forEach((l, v) => console.log(`  ${v}: ${l.join(" ")}`));
console.log("adjacency matrix:");
mat.forEach((row) => console.log("  " + row.join(" ")));
console.log("degrees: " + adj.map((l, v) => `${v}:${l.length}`).join(" "));
console.log(`sum of degrees = ${adj.reduce((s, l) => s + l.length, 0)} = 2E`);
for (const [u, v] of [[3, 4], [0, 5]]) {
  const inList = adj[u].includes(v), inMat = mat[u][v] === 1;
  console.log(`edge ${u}-${v}? list: ${inList ? "yes" : "no"} (scanned ${adj[u].length} entries), matrix: ${inMat ? "yes" : "no"} (1 lookup)`);
}
console.log(`storage: lists ${N + 2 * EDGES.length} cells, matrix ${N * N} cells`);

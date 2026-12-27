// Kruskal's minimum spanning tree algorithm with union-find (Erickson, Algorithms, Section 7.5).
// Usage: node main.js   -- runs on a built-in weighted undirected graph.
// Ties between equal weights are broken by edge index, which makes all weights distinct.

const N = 7;
const EDGES = [[0, 1, 4], [0, 2, 1], [1, 2, 2], [1, 3, 5], [2, 3, 8], [2, 4, 10], [3, 4, 2], [3, 5, 6], [4, 5, 3], [5, 6, 1]];
const parent = [...Array(N).keys()], rank = new Array(N).fill(0);
function find(x) {
  while (parent[x] !== x) { parent[x] = parent[parent[x]]; x = parent[x]; } // path halving
  return x;
}
const order = [...EDGES.keys()].sort((a, b) => EDGES[a][2] - EDGES[b][2] || a - b);
console.log(`Kruskal on V=${N}, E=${EDGES.length}; edges in sorted order:`);
let total = 0, count = 0;
for (const i of order) {
  const [u, v, w] = EDGES[i];
  let ru = find(u), rv = find(v);
  const ws = String(w).padStart(2);
  if (ru === rv) { console.log(`  (${u},${v}) w=${ws}: useless (both ends in one component)`); continue; }
  if (rank[ru] < rank[rv]) [ru, rv] = [rv, ru]; // union by rank
  parent[rv] = ru;
  if (rank[ru] === rank[rv]) rank[ru]++;
  count++; total += w;
  console.log(`  (${u},${v}) w=${ws}: safe -> add`);
}
console.log(`MST has ${count} edges, total weight ${total}`);

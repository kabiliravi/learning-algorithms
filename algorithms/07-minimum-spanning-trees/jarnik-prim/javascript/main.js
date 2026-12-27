// Jarnik's (Prim's) minimum spanning tree algorithm (Erickson, Algorithms, Section 7.4).
// Usage: node main.js [S]   -- start vertex S (default 0).
// Grows one tree from S, always adding the lightest edge with exactly one endpoint in the tree.
// The priority queue is a linear scan over vertices; ties are broken by edge index.

const N = 7;
const EDGES = [[0, 1, 4], [0, 2, 1], [1, 2, 2], [1, 3, 5], [2, 3, 8], [2, 4, 10], [3, 4, 2], [3, 5, 6], [4, 5, 3], [5, 6, 1]];
const s = process.argv[2] !== undefined ? Number(process.argv[2]) : 0;
const adj = Array.from({ length: N }, () => []);
EDGES.forEach(([u, v], i) => { adj[u].push([v, i]); adj[v].push([u, i]); });
const less = (i, j) => EDGES[i][2] < EDGES[j][2] || (EDGES[i][2] === EDGES[j][2] && i < j);
const inTree = new Array(N).fill(false), best = new Array(N).fill(-1); // best[v]: lightest edge tree->v
inTree[s] = true;
for (const [w, i] of adj[s]) best[w] = i;
console.log(`Jarnik/Prim from vertex ${s}`);
let total = 0;
for (let step = 0; step < N - 1; step++) {
  let v = -1;
  for (let x = 0; x < N; x++) if (!inTree[x] && best[x] !== -1 && (v === -1 || less(best[x], best[v]))) v = x; // extract-min
  if (v === -1) break; // graph is disconnected
  const [a, b, w] = EDGES[best[v]];
  inTree[v] = true;
  total += w;
  console.log(`  add (${a},${b}) w=${w} -> vertex ${v} joins the tree`);
  for (const [x, i] of adj[v]) if (!inTree[x] && (best[x] === -1 || less(i, best[x]))) best[x] = i; // decrease-key
}
console.log(`MST total weight ${total}`);

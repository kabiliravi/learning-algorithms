// Depth-first search: preorder, postorder, clock times and edge classification
// (Erickson, Algorithms, Section 6.1).
// Usage: node main.js   -- runs DFSALL on a built-in directed graph.

const N = 8;
const EDGES = [[0, 1], [0, 2], [0, 4], [0, 5], [1, 3], [2, 3], [2, 6], [3, 4], [4, 1], [5, 6], [6, 7], [7, 5]];
const adj = Array.from({ length: N }, () => []);
for (const [u, v] of EDGES) adj[u].push(v);
const pre = new Array(N).fill(0), post = new Array(N).fill(0), parent = new Array(N).fill(-1);
const preorder = [], postorder = [];
let clock = 0;

function dfs(v) {
  pre[v] = ++clock; // v becomes active
  preorder.push(v);
  for (const w of adj[v]) if (pre[w] === 0) { parent[w] = v; dfs(w); }
  post[v] = ++clock; // v is finished
  postorder.push(v);
}

for (let v = 0; v < N; v++) if (pre[v] === 0) dfs(v); // DFSALL
console.log(`DFS of a directed graph with V=${N}, E=${EDGES.length}`);
for (let v = 0; v < N; v++) console.log(`  vertex ${v}: [pre ${String(pre[v]).padStart(2)}, post ${String(post[v]).padStart(2)}] parent ${parent[v]}`);
console.log(`preorder  [${preorder.join(", ")}]`);
console.log(`postorder [${postorder.join(", ")}]`);
for (const [u, v] of EDGES) { // compare the active intervals [pre, post]
  let kind;
  if (parent[v] === u) kind = "tree";
  else if (pre[u] < pre[v] && post[v] < post[u]) kind = "forward";
  else if (pre[v] <= pre[u] && post[u] <= post[v]) kind = "back";
  else kind = "cross";
  console.log(`  edge ${u}->${v}: ${kind}`);
}

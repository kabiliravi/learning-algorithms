// Dynamic programming in DAGs: longest path to a target and number of paths,
// evaluated in DFS postorder (Erickson, Algorithms, Section 6.4).
// Usage: node main.js [S T]   -- source and target vertices (default 0 and 4).

const N = 9;
const EDGES = [[0, 1, 3], [0, 2, 2], [1, 3, 4], [2, 3, 1], [3, 4, 2], [2, 5, 7], [5, 4, 1], [6, 5, 2], [6, 7, 3], [7, 4, 5], [4, 8, 1]];

function solve(t) {
  const adj = Array.from({ length: N }, () => []);
  for (const [u, v, w] of EDGES) adj[u].push([v, w]);
  const llp = new Array(N).fill(null); // LLP(v): longest path v ~> t, null = no path
  const next = new Array(N).fill(-1), paths = new Array(N).fill(0), done = new Array(N).fill(false);
  function dfs(v) { // memoized recursion = DP in postorder
    done[v] = true;
    if (v === t) { llp[v] = 0; paths[v] = 1; return; }
    for (const [w, wt] of adj[v]) {
      if (!done[w]) dfs(w);
      paths[v] += paths[w];
      if (llp[w] !== null && (llp[v] === null || wt + llp[w] > llp[v])) { llp[v] = wt + llp[w]; next[v] = w; }
    }
  }
  for (let v = 0; v < N; v++) if (!done[v]) dfs(v);
  return [llp, next, paths];
}

const a = process.argv.slice(2).map(Number);
const [s, t] = a.length === 2 ? a : [0, 4];
const [llp, next, paths] = solve(t);
console.log(`Longest paths to t=${t} in a weighted DAG with V=${N}, E=${EDGES.length}`);
for (let v = 0; v < N; v++) console.log(`  LLP(${v}) = ${(llp[v] === null ? "-inf" : String(llp[v])).padStart(4)}, paths to t = ${paths[v]}`);
if (llp[s] === null) {
  console.log(`no path from ${s} to ${t}`);
} else {
  const path = [s];
  for (let v = s; v !== t;) { v = next[v]; path.push(v); }
  console.log(`longest path ${s} ~> ${t}: ${path.join(" -> ")} (length ${llp[s]})`);
}

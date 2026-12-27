// Detecting directed cycles with depth-first search (Erickson, Algorithms, Section 6.2).
// Usage: node main.js   -- checks a cyclic graph and a DAG; prints a cycle if one exists.

const GRAPHS = [
  ["cyclic", 8, [[0, 1], [0, 2], [0, 4], [0, 5], [1, 3], [2, 3], [2, 6], [3, 4], [4, 1], [5, 6], [6, 7], [7, 5]]],
  ["dag", 8, [[0, 1], [0, 2], [1, 3], [2, 3], [3, 4], [2, 5], [5, 4], [6, 5], [6, 7], [7, 4]]],
  ["self-loop", 2, [[0, 1], [1, 1]]],
];

function findCycle(n, edges) {
  const adj = Array.from({ length: n }, () => []);
  for (const [u, v] of edges) adj[u].push(v);
  const status = new Array(n).fill("new"), parent = new Array(n).fill(-1);
  function dfs(v) {
    status[v] = "active";
    for (const w of adj[v]) {
      if (status[w] === "active") { // back edge v->w closes a cycle
        const cycle = [v];
        for (let x = v; x !== w;) { x = parent[x]; cycle.push(x); }
        return [...cycle.reverse(), w];
      }
      if (status[w] === "new") {
        parent[w] = v;
        const found = dfs(w);
        if (found) return found;
      }
    }
    status[v] = "finished";
    return null;
  }
  for (let v = 0; v < n; v++) {
    if (status[v] === "new") { const found = dfs(v); if (found) return found; }
  }
  return null;
}

console.log("Directed cycle detection");
for (const [name, n, edges] of GRAPHS) {
  const cycle = findCycle(n, edges);
  console.log(cycle === null ? `${name}: acyclic (a DAG)` : `${name}: cycle ${cycle.join(" -> ")}`);
}

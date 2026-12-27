// Topological sort of a DAG by reversing the DFS postorder (Erickson, Algorithms, Section 6.3).
// Usage: node main.js   -- sorts a built-in DAG of tasks with dependencies.

const TASKS = ["shop", "chop", "boil", "mix", "serve", "bake", "preheat", "grease"];
const EDGES = [[0, 1], [0, 2], [1, 3], [2, 3], [3, 4], [2, 5], [5, 4], [6, 5], [6, 7], [7, 4]];

function topologicalSort(n, adj) {
  const seen = new Array(n).fill(false), postorder = [];
  function dfs(v) {
    seen[v] = true;
    for (const w of adj[v]) if (!seen[w]) dfs(w);
    postorder.push(v); // v finishes after everything it can reach
  }
  for (let v = 0; v < n; v++) if (!seen[v]) dfs(v);
  return postorder.reverse(); // every edge u->v has u before v
}

const n = TASKS.length;
const adj = Array.from({ length: n }, () => []);
for (const [u, v] of EDGES) adj[u].push(v);
const order = topologicalSort(n, adj);
const position = new Map(order.map((v, i) => [v, i]));
console.log("Topological sort (reverse postorder)");
console.log("edges: " + EDGES.map(([u, v]) => `${TASKS[u]}->${TASKS[v]}`).join(", "));
console.log(`order (vertex ids): [${order.join(", ")}]`);
console.log("order (names): " + order.map((v) => TASKS[v]).join(" "));
console.log(`every edge points forward: ${EDGES.every(([u, v]) => position.get(u) < position.get(v)) ? "yes" : "no"}`);

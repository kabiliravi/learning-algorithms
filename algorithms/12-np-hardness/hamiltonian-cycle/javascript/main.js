// Hamiltonian cycle by backtracking (Erickson, Algorithms, Section 12.11).
// Usage: node main.js   -- searches two built-in graphs.
// Extends a path from vertex 0, trying neighbors in increasing order, and counts recursive calls.

const GRAPHS = [
  ["cube Q3", 8, [[0, 1], [1, 3], [3, 2], [2, 0], [4, 5], [5, 7], [7, 6], [6, 4], [0, 4], [1, 5], [2, 6], [3, 7]]],
  ["Petersen graph", 10, [[0, 1], [1, 2], [2, 3], [3, 4], [4, 0], [0, 5], [1, 6], [2, 7], [3, 8], [4, 9], [5, 7], [7, 9], [9, 6], [6, 8], [8, 5]]],
];

function hamiltonianCycle(n, edges) {
  const adj = Array.from({ length: n }, () => []);
  for (const [u, v] of edges) { adj[u].push(v); adj[v].push(u); }
  for (const a of adj) a.sort((x, y) => x - y);
  const path = [0], used = new Array(n).fill(false);
  used[0] = true;
  let calls = 0;
  function extend() {
    calls++;
    const u = path[path.length - 1];
    if (path.length === n) return adj[u].includes(0); // close the cycle
    for (const v of adj[u]) {
      if (used[v]) continue;
      used[v] = true; path.push(v);
      if (extend()) return true;
      path.pop(); used[v] = false;
    }
    return false;
  }
  return [extend() ? [...path, 0] : null, calls];
}

for (const [name, n, edges] of GRAPHS) {
  const [cycle, calls] = hamiltonianCycle(n, edges);
  console.log(cycle === null ? `${name}: no Hamiltonian cycle (${calls} recursive calls)` : `${name}: Hamiltonian cycle ${cycle.join(" -> ")} (${calls} recursive calls)`);
}

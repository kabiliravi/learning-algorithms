// 3-coloring by backtracking (Erickson, Algorithms, Section 12.10).
// Usage: node main.js   -- tries to 3-color three built-in graphs.
// Vertices are colored in index order, colors tried in order 0, 1, 2.

const GRAPHS = [
  ["Petersen graph", 10, [[0, 1], [1, 2], [2, 3], [3, 4], [4, 0], [0, 5], [1, 6], [2, 7], [3, 8], [4, 9], [5, 7], [7, 9], [9, 6], [6, 8], [8, 5]]],
  ["K4", 4, [[0, 1], [0, 2], [0, 3], [1, 2], [1, 3], [2, 3]]],
  ["wheel W5 (hub 0 + 5-cycle)", 6, [[0, 1], [0, 2], [0, 3], [0, 4], [0, 5], [1, 2], [2, 3], [3, 4], [4, 5], [5, 1]]],
];
const NAMES = ["red", "green", "blue"];

function threeColor(n, edges) {
  const adj = Array.from({ length: n }, () => []);
  for (const [u, v] of edges) { adj[u].push(v); adj[v].push(u); }
  const color = new Array(n).fill(-1);
  let calls = 0;
  function extend(v) {
    calls++;
    if (v === n) return true;
    for (let c = 0; c < 3; c++)
      if (adj[v].every((w) => color[w] !== c)) { color[v] = c; if (extend(v + 1)) return true; }
    color[v] = -1;
    return false;
  }
  const ok = extend(0);
  return [ok ? color : null, calls];
}

for (const [name, n, edges] of GRAPHS) {
  const [coloring, calls] = threeColor(n, edges);
  if (coloring === null) console.log(`${name}: NOT 3-colorable (${calls} recursive calls)`);
  else {
    console.log(`${name}: 3-colorable (${calls} recursive calls)`);
    console.log("  " + coloring.map((c, v) => `${v}=${NAMES[c]}`).join(", "));
  }
}

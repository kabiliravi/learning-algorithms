// Strong components in one depth-first search: Tarjan's algorithm with low values
// (Erickson, Algorithms, Section 6.6).
// Usage: node main.js   -- runs on a built-in directed graph.

const N = 8;
const EDGES = [[0, 1], [1, 2], [2, 0], [2, 3], [3, 4], [4, 5], [5, 3], [6, 5], [6, 7], [7, 6]];

function tarjan(n, edges) {
  const adj = Array.from({ length: n }, () => []);
  for (const [u, v] of edges) adj[u].push(v);
  const pre = new Array(n).fill(0), low = new Array(n).fill(0), onStack = new Array(n).fill(false);
  const stack = [], components = [];
  let clock = 0;
  function dfs(v) {
    pre[v] = low[v] = ++clock;
    stack.push(v); onStack[v] = true;
    for (const w of adj[v]) {
      if (pre[w] === 0) { dfs(w); low[v] = Math.min(low[v], low[w]); }
      else if (onStack[w]) low[v] = Math.min(low[v], pre[w]); // w's component is not finished yet
    }
    if (low[v] === pre[v]) { // v is the root of a strong component
      const comp = [];
      let w;
      do { w = stack.pop(); onStack[w] = false; comp.push(w); } while (w !== v);
      components.push(comp.sort((a, b) => a - b));
    }
  }
  for (let v = 0; v < n; v++) if (pre[v] === 0) dfs(v);
  return [pre, low, components];
}

const [pre, low, comps] = tarjan(N, EDGES);
console.log("Strong components (Tarjan)");
console.log(`pre [${pre.join(", ")}]`);
console.log(`low [${low.join(", ")}]`);
console.log(`${comps.length} components, found sink-first:`);
comps.forEach((c, i) => console.log(`  C${i}: [${c.join(", ")}]`));

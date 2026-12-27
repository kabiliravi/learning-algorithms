// Strong components in linear time: Kosaraju and Sharir's two-pass algorithm
// (Erickson, Algorithms, Sections 6.5-6.6).
// Usage: node main.js   -- runs on a built-in directed graph.

const N = 8;
const EDGES = [[0, 1], [1, 2], [2, 0], [2, 3], [3, 4], [4, 5], [5, 3], [6, 5], [6, 7], [7, 6]];

function kosarajuSharir(n, edges) {
  const adj = Array.from({ length: n }, () => []), radj = Array.from({ length: n }, () => []);
  for (const [u, v] of edges) { adj[u].push(v); radj[v].push(u); }
  const seen = new Array(n).fill(false), stack = [];
  function dfsRev(v) { // pass 1: DFS of rev(G), pushing vertices in postorder
    seen[v] = true;
    for (const w of radj[v]) if (!seen[w]) dfsRev(w);
    stack.push(v);
  }
  for (let v = 0; v < n; v++) if (!seen[v]) dfsRev(v);
  const root = new Array(n).fill(-1), components = [];
  function label(v, r, comp) {
    root[v] = r;
    comp.push(v);
    for (const w of adj[v]) if (root[w] === -1) label(w, r, comp);
  }
  while (stack.length) { // pass 2: each search in G peels off one sink component
    const v = stack.pop();
    if (root[v] === -1) {
      const comp = [];
      label(v, v, comp);
      components.push(comp.sort((a, b) => a - b));
    }
  }
  return [root, components];
}

const [root, comps] = kosarajuSharir(N, EDGES);
const cid = new Array(N);
comps.forEach((c, i) => c.forEach((v) => (cid[v] = i)));
console.log("Strong components (Kosaraju-Sharir)");
console.log(`${comps.length} components, found sink-first:`);
comps.forEach((c, i) => console.log(`  C${i}: [${c.join(", ")}]`));
console.log(`root label of each vertex: [${root.join(", ")}]`);
const dag = [...new Set(EDGES.filter(([u, v]) => cid[u] !== cid[v]).map(([u, v]) => cid[u] * 1000 + cid[v]))].sort((a, b) => a - b);
console.log("condensation DAG edges: " + dag.map((k) => `C${Math.floor(k / 1000)}->C${k % 1000}`).join(", "));

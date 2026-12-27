// Counting and labeling connected components with whatever-first search over all vertices
// (Erickson, Algorithms, Section 5.6 "Disconnected Graphs").
// Usage: node main.js   -- runs on a built-in graph with three components.

const N = 11;
const EDGES = [[0, 1], [0, 2], [1, 3], [2, 3], [3, 4], [4, 5], [5, 6], [4, 6], [7, 8], [8, 9]];

function countAndLabel(adj) {
  const comp = new Array(adj.length).fill(-1);
  let count = 0;
  for (let v = 0; v < adj.length; v++) { // WFSALL: start a new search at each unmarked vertex
    if (comp[v] !== -1) continue;
    const stack = [v];
    while (stack.length) {
      const u = stack.pop();
      if (comp[u] === -1) {
        comp[u] = count;
        for (const w of adj[u]) if (comp[w] === -1) stack.push(w);
      }
    }
    count++;
  }
  return [count, comp];
}

const adj = Array.from({ length: N }, () => []);
for (const [u, v] of EDGES) { adj[u].push(v); adj[v].push(u); }
const [count, comp] = countAndLabel(adj);
console.log(`Connected components of a graph with V=${N}, E=${EDGES.length}`);
console.log(`number of components: ${count}`);
console.log(`component label of each vertex: [${comp.join(", ")}]`);
for (let c = 0; c < count; c++) console.log(`  component ${c}: [${[...comp.keys()].filter((v) => comp[v] === c).join(", ")}]`);
for (const [u, v] of [[0, 6], [2, 8], [10, 10]]) console.log(`connected(${u}, ${v})? ${comp[u] === comp[v] ? "yes" : "no"}`);

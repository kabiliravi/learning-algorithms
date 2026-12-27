// Boruvka's minimum spanning tree algorithm (Erickson, Algorithms, Section 7.3).
// Usage: node main.js   -- runs on a built-in weighted undirected graph.
// Each round, every component adds its lightest outgoing (safe) edge; the number of
// components at least halves, so there are at most ceil(log2 V) rounds. Ties: edge index.

const N = 7;
const EDGES = [[0, 1, 4], [0, 2, 1], [1, 2, 2], [1, 3, 5], [2, 3, 8], [2, 4, 10], [3, 4, 2], [3, 5, 6], [4, 5, 3], [5, 6, 1]];
const less = (i, j) => EDGES[i][2] < EDGES[j][2] || (EDGES[i][2] === EDGES[j][2] && i < j);

function labelComponents(treeAdj) { // COUNTANDLABEL: whatever-first search over the forest F
  const comp = new Array(N).fill(-1);
  let count = 0;
  for (let s = 0; s < N; s++) {
    if (comp[s] !== -1) continue;
    const stack = [s];
    comp[s] = count;
    while (stack.length) {
      const v = stack.pop();
      for (const w of treeAdj[v]) if (comp[w] === -1) { comp[w] = count; stack.push(w); }
    }
    count++;
  }
  return [comp, count];
}

const treeAdj = Array.from({ length: N }, () => []), inF = new Array(EDGES.length).fill(false);
let total = 0, rounds = 0;
console.log(`Boruvka on V=${N}, E=${EDGES.length}`);
for (;;) {
  const [comp, count] = labelComponents(treeAdj);
  if (count === 1) break;
  rounds++;
  const safe = new Array(count).fill(-1); // lightest edge leaving each component
  EDGES.forEach(([u, v], i) => {
    const cu = comp[u], cv = comp[v];
    if (cu === cv) return;
    if (safe[cu] === -1 || less(i, safe[cu])) safe[cu] = i;
    if (safe[cv] === -1 || less(i, safe[cv])) safe[cv] = i;
  });
  const added = [];
  for (let c = 0; c < count; c++) {
    const i = safe[c];
    if (i !== -1 && !inF[i]) {
      inF[i] = true;
      const [u, v, w] = EDGES[i];
      treeAdj[u].push(v); treeAdj[v].push(u);
      total += w;
      added.push(`(${u},${v}) w=${w}`);
    }
  }
  console.log(`  round ${rounds}: ${count} components [${comp.join(", ")}]`);
  console.log(`    safe edges added: ${added.join(", ")}`);
}
console.log(`MST total weight ${total} after ${rounds} rounds`);

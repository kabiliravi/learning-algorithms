// Whatever-first search with three kinds of bag: stack (depth-first-ish), queue
// (breadth-first) and priority queue (best-first) (Erickson, Algorithms, Sections 5.5-5.6).
// Usage: node main.js [S]   -- start vertex (default 0).

const N = 7;
const EDGES = [[0, 1, 4], [0, 2, 1], [1, 2, 2], [1, 3, 5], [2, 3, 8], [2, 4, 10], [3, 4, 2], [3, 5, 6], [4, 5, 3], [5, 6, 1]];
const adj = Array.from({ length: N }, () => []);
for (const [u, v, w] of EDGES) { adj[u].push([v, w]); adj[v].push([u, w]); }
adj.forEach((l) => l.sort((a, b) => a[0] - b[0] || a[1] - b[1]));

// Put [parent, vertex, edge weight] triples into the bag; mark a vertex when it is taken out.
function whateverFirstSearch(s, kind) {
  const bag = [[-1, s, 0]];
  const marked = new Array(N).fill(false), parent = new Array(N).fill(-1), depth = new Array(N).fill(0);
  const order = [];
  let inserts = 1, treeWeight = 0;
  while (bag.length) {
    let item;
    if (kind === "stack") item = bag.pop();
    else if (kind === "queue") item = bag.shift();
    else {
      let k = 0;
      for (let i = 1; i < bag.length; i++) {
        const a = bag[i], b = bag[k];
        if (a[2] < b[2] || (a[2] === b[2] && (a[1] < b[1] || (a[1] === b[1] && a[0] < b[0])))) k = i;
      }
      item = bag.splice(k, 1)[0];
    }
    const [p, v, w] = item;
    if (!marked[v]) {
      marked[v] = true;
      parent[v] = p;
      depth[v] = p >= 0 ? depth[p] + 1 : 0;
      treeWeight += w;
      order.push(v);
      for (const [u, wt] of adj[v]) { bag.push([v, u, wt]); inserts++; }
    }
  }
  return [order, parent, depth, inserts, treeWeight];
}

const s = process.argv[2] ? Number(process.argv[2]) : 0;
const fmt = (a) => `[${a.join(", ")}]`;
console.log(`Whatever-first search from ${s} (V=${N}, E=${EDGES.length})`);
for (const kind of ["stack", "queue", "priority"]) {
  const [order, parent, depth, inserts, tw] = whateverFirstSearch(s, kind);
  console.log(`${kind.padStart(8)} bag: visit order ${fmt(order)}`);
  console.log(`          parents ${fmt(parent)}, ${inserts} bag insertions`);
  if (kind === "queue") console.log(`          depths (fewest edges from ${s}) ${fmt(depth)}`);
  if (kind === "priority") console.log(`          tree weight ${tw} (best-first by edge weight is Jarnik/Prim)`);
}

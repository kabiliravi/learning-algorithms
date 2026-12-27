// All-pairs shortest paths by min-plus ("funny") matrix multiplication with repeated squaring
// (Erickson, Algorithms, Sections 9.6-9.7).
// Usage: node main.js   -- runs on a built-in directed graph with negative edges.
// D_l[u][v] = shortest walk u ~> v with at most l edges; D_{2l} = D_l (min,+) D_l.

const N = 5;
const EDGES = [[0, 1, 6], [0, 2, 7], [1, 2, 8], [1, 3, 5], [1, 4, -4], [2, 3, -3], [2, 4, 9], [3, 1, -2], [4, 0, 2], [4, 3, 7]];
const pad = (x) => String(x).padStart(5);
function show(d) {
  console.log("       " + [...Array(N).keys()].map(pad).join(""));
  d.forEach((row, u) => console.log(`  ${String(u).padStart(3)}: ` + row.map((x) => pad(x === Infinity ? "inf" : x)).join("")));
}
function funnyMultiply(a, b) { // (a (min,+) b)[u][v] = min over x of a[u][x] + b[x][v]
  const c = Array.from({ length: N }, () => new Array(N).fill(Infinity));
  for (let u = 0; u < N; u++)
    for (let v = 0; v < N; v++)
      for (let x = 0; x < N; x++) c[u][v] = Math.min(c[u][v], a[u][x] + b[x][v]);
  return c;
}
let d = Array.from({ length: N }, (_, u) => Array.from({ length: N }, (_, v) => (u === v ? 0 : Infinity)));
for (const [u, v, w] of EDGES) d[u][v] = w;
console.log(`Min-plus repeated squaring on V=${N}, E=${EDGES.length}`);
console.log("D_1 (at most 1 edge):");
show(d);
let len = 1;
while (len < N - 1) {
  d = funnyMultiply(d, d);
  len *= 2;
  console.log(`D_${len} (at most ${len} edges):`);
  show(d);
}
console.log(`${len} >= V-1 = ${N - 1}, so D_${len} holds the shortest-path distances`);

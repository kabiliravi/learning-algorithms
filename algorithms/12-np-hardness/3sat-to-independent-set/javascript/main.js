// The reduction 3SAT -> MaxIndependentSet (Erickson, Algorithms, Section 12.7).
// Usage: node main.js   -- reduces a built-in 3CNF formula and solves the graph by brute force.
// One vertex per literal occurrence; a triangle per clause; an edge between every x and !x.
// The formula is satisfiable iff the graph has an independent set of size k = number of clauses.

const N_VARS = 4;
const CLAUSES = [[1, 2, 3], [2, -3, -4], [-1, 3, 4], [1, -2, -4]];
const lit = (l) => (l > 0 ? `x${l}` : `!x${-l}`);
const k = CLAUSES.length;
const verts = [];
CLAUSES.forEach((clause, c) => clause.forEach((l) => verts.push([c, l]))); // vertex id = 3c + position
const n = verts.length;
const adj = Array.from({ length: n }, () => new Array(n).fill(false));
let edges = 0;
for (let a = 0; a < n; a++)
  for (let b = a + 1; b < n; b++)
    if (verts[a][0] === verts[b][0] || verts[a][1] === -verts[b][1]) { adj[a][b] = adj[b][a] = true; edges++; }
console.log("3CNF formula: " + CLAUSES.map((c) => "(" + c.map(lit).join(" | ") + ")").join(" & "));
console.log(`graph: ${n} vertices (one per literal), ${edges} edges, target k = ${k}`);
let best = -1, bestMask = 0;
for (let mask = 0; mask < 1 << n; mask++) { // brute-force MaxIndSet
  const members = [];
  for (let v = 0; v < n; v++) if ((mask >> v) & 1) members.push(v);
  let independent = true;
  for (let i = 0; i < members.length && independent; i++)
    for (let j = i + 1; j < members.length; j++) if (adj[members[i]][members[j]]) { independent = false; break; }
  if (independent && members.length > best) { best = members.length; bestMask = mask; }
}
const chosen = [];
for (let v = 0; v < n; v++) if ((bestMask >> v) & 1) chosen.push(v);
console.log(`maximum independent set has size ${best}: ` + chosen.map((v) => `${lit(verts[v][1])} (clause ${verts[v][0]})`).join(", "));
if (best < k) {
  console.log("size < k, so the formula is unsatisfiable");
} else {
  const value = new Array(N_VARS + 1).fill(0); // unmentioned variables: false
  for (const v of chosen) { const l = verts[v][1]; value[Math.abs(l)] = l > 0 ? 1 : 0; }
  const ok = CLAUSES.every((c) => c.some((l) => value[Math.abs(l)] === (l > 0 ? 1 : 0)));
  const asg = [...Array(N_VARS).keys()].map((i) => `x${i + 1}=${value[i + 1]}`).join(" ");
  console.log(`size = k, so the formula is satisfiable: ${asg} (check: ${ok ? "satisfied" : "NOT satisfied"})`);
}

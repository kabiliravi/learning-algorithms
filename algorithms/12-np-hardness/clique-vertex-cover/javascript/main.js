// Independent set, clique, and vertex cover are the same problem in disguise
// (Erickson, Algorithms, Section 12.9).
// Usage: node main.js   -- brute-forces all three on a built-in graph.
// S is independent in G <=> S is a clique in the complement <=> V \ S is a vertex cover of G.

const N = 7;
const EDGES = [[0, 1], [0, 2], [1, 2], [1, 3], [2, 4], [3, 4], [3, 5], [4, 6], [5, 6], [2, 3]];
const adj = Array.from({ length: N }, () => new Array(N).fill(false));
for (const [u, v] of EDGES) adj[u][v] = adj[v][u] = true;
const members = (m) => [...Array(N).keys()].filter((v) => (m >> v) & 1);
const size = (m) => members(m).length;
const allPairs = (m, pred) => { const s = members(m); return s.every((a, i) => s.slice(i + 1).every((b) => pred(a, b))); };
function bestSubset(ok, maximize) {
  let best = null;
  for (let mask = 0; mask < 1 << N; mask++)
    if (ok(mask) && (best === null || (maximize ? size(mask) > size(best) : size(mask) < size(best)))) best = mask;
  return best;
}
const independent = (m) => allPairs(m, (a, b) => !adj[a][b]);
const clique = (m) => allPairs(m, (a, b) => adj[a][b]);
const cover = (m) => EDGES.every(([u, v]) => ((m >> u) & 1) || ((m >> v) & 1));
const fmt = (m) => `size ${size(m)} [${members(m).join(", ")}]`;
console.log(`graph G: V=${N}, E=${EDGES.length}; complement has ${(N * (N - 1)) / 2 - EDGES.length} edges`);
const i = bestSubset(independent, true);
console.log(`maximum independent set of G:   ${fmt(i)}`);
console.log(`maximum clique of complement:   ${fmt(bestSubset(independent, true))}`); // a clique in the complement = independent in G
console.log(`minimum vertex cover of G:      ${fmt(bestSubset(cover, false))}`);
const comp = ((1 << N) - 1) ^ i;
console.log(`V minus the independent set:    ${fmt(comp)} (is a cover: ${cover(comp) ? "yes" : "no"})`);
console.log(`maximum clique of G itself:     ${fmt(bestSubset(clique, true))}`);

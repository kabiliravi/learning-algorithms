// Ford-Fulkerson maximum flow with depth-first augmenting paths, plus the minimum cut
// read off the final residual graph (Erickson, Algorithms, Sections 10.1-10.4).
// Usage: node main.js   -- runs on a built-in flow network, s = 0, t = 5.

const N = 6, S = 0, T = 5;
const EDGES = [[0, 1, 16], [0, 2, 13], [1, 2, 10], [2, 1, 4], [1, 3, 12], [3, 2, 9], [2, 4, 14], [4, 3, 7], [3, 5, 20], [4, 5, 4]];
const res = Array.from({ length: N }, () => new Array(N).fill(0)); // residual capacities
for (const [u, v, c] of EDGES) res[u][v] += c;

function dfsPath() { // any s->t path in the residual graph, neighbors tried in increasing order
  const parent = new Array(N).fill(-1), seen = new Array(N).fill(false);
  function go(u) {
    seen[u] = true;
    if (u === T) return true;
    for (let v = 0; v < N; v++) if (res[u][v] > 0 && !seen[v]) { parent[v] = u; if (go(v)) return true; }
    return false;
  }
  if (!go(S)) return null;
  const path = [T];
  while (path[path.length - 1] !== S) path.push(parent[path[path.length - 1]]);
  return path.reverse();
}

console.log(`Ford-Fulkerson on V=${N}, E=${EDGES.length}, s=${S}, t=${T}`);
let total = 0, path;
while ((path = dfsPath()) !== null) {
  let b = Infinity;
  for (let i = 0; i + 1 < path.length; i++) b = Math.min(b, res[path[i]][path[i + 1]]); // bottleneck
  for (let i = 0; i + 1 < path.length; i++) { res[path[i]][path[i + 1]] -= b; res[path[i + 1]][path[i]] += b; }
  total += b;
  console.log(`  augment ${path.join(" -> ")} by ${b} (flow now ${total})`);
}
console.log(`maximum flow value |f*| = ${total}`);
const reach = new Array(N).fill(false), stack = [S]; // S side = reachable from s in the residual graph
reach[S] = true;
while (stack.length) {
  const u = stack.pop();
  for (let v = 0; v < N; v++) if (res[u][v] > 0 && !reach[v]) { reach[v] = true; stack.push(v); }
}
const sideS = [], sideT = [];
for (let v = 0; v < N; v++) (reach[v] ? sideS : sideT).push(v);
const cut = EDGES.filter(([u, v]) => reach[u] && !reach[v]);
console.log(`minimum cut: S = [${sideS.join(", ")}], T = [${sideT.join(", ")}]`);
console.log("  cut edges: " + cut.map(([u, v, c]) => `${u}->${v} (cap ${c})`).join(", "));
console.log(`  cut capacity ||S,T|| = ${cut.reduce((a, [, , c]) => a + c, 0)}`);

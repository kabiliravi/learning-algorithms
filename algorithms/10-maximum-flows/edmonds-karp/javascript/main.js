// Edmonds-Karp maximum flow: always augment along a shortest (fewest-edges) residual path,
// found by breadth-first search (Erickson, Algorithms, Section 10.6).
// Usage: node main.js   -- runs on a built-in flow network, s = 0, t = 5.
// At most O(VE) augmentations, so O(VE^2) time overall, independent of the capacities.

const N = 6, S = 0, T = 5;
const EDGES = [[0, 1, 16], [0, 2, 13], [1, 2, 10], [2, 1, 4], [1, 3, 12], [3, 2, 9], [2, 4, 14], [4, 3, 7], [3, 5, 20], [4, 5, 4]];
const res = Array.from({ length: N }, () => new Array(N).fill(0));
for (const [u, v, c] of EDGES) res[u][v] += c;

function bfsPath() {
  const parent = new Array(N).fill(-1);
  parent[S] = S;
  const queue = [S];
  for (let h = 0; h < queue.length; h++) {
    const u = queue[h];
    for (let v = 0; v < N; v++) if (res[u][v] > 0 && parent[v] === -1) { parent[v] = u; queue.push(v); }
  }
  if (parent[T] === -1) return null;
  const path = [T];
  while (path[path.length - 1] !== S) path.push(parent[path[path.length - 1]]);
  return path.reverse();
}

console.log(`Edmonds-Karp on V=${N}, E=${EDGES.length}, s=${S}, t=${T}`);
let total = 0, rounds = 0, path;
while ((path = bfsPath()) !== null) {
  let b = Infinity;
  for (let i = 0; i + 1 < path.length; i++) b = Math.min(b, res[path[i]][path[i + 1]]);
  for (let i = 0; i + 1 < path.length; i++) { res[path[i]][path[i + 1]] -= b; res[path[i + 1]][path[i]] += b; }
  total += b;
  rounds++;
  console.log(`  augmentation ${rounds}: ${path.join(" -> ")} (${path.length - 1} edges) by ${b}`);
}
console.log(`maximum flow value ${total} after ${rounds} augmentations`);
console.log("edge flows: " + EDGES.map(([u, v, c]) => `${u}->${v}:${Math.min(Math.max(0, c - res[u][v]), c)}/${c}`).join(", "));

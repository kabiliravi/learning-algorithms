// Optimal binary search trees by dynamic programming, O(n^3) (Erickson, Algorithms, Section 3.9).
// Usage: node main.js [F1 F2 ...]   -- access frequencies of keys 1..n in sorted order.

// cost[i][k] for keys i..k (1-based); root[i][k] is the smallest optimal root.
function optimalBst(f) {
  const n = f.length;
  const pre = new Array(n + 1).fill(0);
  for (let i = 0; i < n; i++) pre[i + 1] = pre[i] + f[i]; // F(i, k) = pre[k] - pre[i-1]
  const cost = Array.from({ length: n + 2 }, () => new Array(n + 2).fill(0));
  const root = Array.from({ length: n + 2 }, () => new Array(n + 2).fill(0));
  for (let d = 0; d < n; d++) { // by increasing interval length k - i = d
    for (let i = 1; i + d <= n; i++) {
      const k = i + d;
      let best = Infinity, bestR = 0;
      for (let r = i; r <= k; r++) {
        const c = cost[i][r - 1] + cost[r + 1][k];
        if (c < best) { best = c; bestR = r; }
      }
      cost[i][k] = pre[k] - pre[i - 1] + best;
      root[i][k] = bestR;
    }
  }
  return [cost, root];
}

function render(root, i, k) {
  if (i > k) return "-";
  const r = root[i][k];
  return i === k ? String(r) : `${r}(${render(root, i, r - 1)}, ${render(root, r + 1, k)})`;
}

console.log("Optimal binary search tree (dynamic programming); keys are 1..n");
const args = process.argv.slice(2);
const samples = args.length ? [args.map(Number)]
  : [[5, 2, 8, 1, 4, 9, 3], [1, 1, 1, 1, 1, 1, 1], [3, 1, 4, 1, 5, 9, 2, 6, 5, 3], [10]];
for (const f of samples) {
  const [cost, root] = optimalBst(f);
  console.log(`frequencies [${f.join(", ")}]: optimal cost ${cost[1][f.length]}, tree ${render(root, 1, f.length)}`);
}
if (!args.length) {
  const f = Array.from({ length: 60 }, (_, i) => ((i * 13) % 17) + 1);
  const [cost, root] = optimalBst(f);
  console.log(`n=60: optimal cost ${cost[1][60]}, root ${root[1][60]}`);
}

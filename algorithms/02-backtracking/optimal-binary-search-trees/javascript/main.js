// Optimal binary search trees by backtracking (Erickson, Algorithms, Section 2.8).
// Usage: node main.js [F1 F2 ...]   -- access frequencies of keys 1..n in sorted order.

let calls = 0;

// Minimum total cost sum f[x] * depth(x) of a BST on keys i..k (0-based, inclusive).
function optCost(f, i, k) {
  calls++;
  if (i > k) return 0;
  let total = 0;
  for (let x = i; x <= k; x++) total += f[x]; // every key is one level deeper than the root
  let best = Infinity;
  for (let r = i; r <= k; r++) best = Math.min(best, optCost(f, i, r - 1) + optCost(f, r + 1, k));
  return total + best;
}

console.log("Optimal binary search tree (backtracking)");
const args = process.argv.slice(2);
const samples = args.length ? [args.map(Number)]
  : [[5, 2, 8, 1, 4, 9, 3], [1, 1, 1, 1, 1, 1, 1], [3, 1, 4, 1, 5, 9, 2, 6, 5, 3], [10]];
for (const f of samples) {
  calls = 0;
  const c = optCost(f, 0, f.length - 1);
  console.log(`frequencies [${f.join(", ")}]: optimal cost ${c} (${calls} calls)`);
}

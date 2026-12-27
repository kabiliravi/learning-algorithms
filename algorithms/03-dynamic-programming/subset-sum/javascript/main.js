// Subset Sum by dynamic programming, O(nT) time (Erickson, Algorithms, Section 3.8).
// Usage: node main.js T X1 X2 ...

// ss[i][s] is true iff some subset of x[i..] sums to s. Returns one subset or null.
function subsetSum(x, t) {
  const n = x.length;
  const ss = Array.from({ length: n + 1 }, () => new Array(t + 1).fill(false));
  ss[n][0] = true;
  for (let i = n - 1; i >= 0; i--) { // row i depends only on row i+1
    for (let s = 0; s <= t; s++) ss[i][s] = ss[i + 1][s] || (s >= x[i] && ss[i + 1][s - x[i]]);
  }
  if (!ss[0][t]) return null;
  const subset = [];
  let s = t;
  for (let i = 0; i < n; i++) { // reconstruct, preferring to include x[i]
    if (s >= x[i] && ss[i + 1][s - x[i]]) { subset.push(x[i]); s -= x[i]; }
  }
  return subset;
}

const fmt = (a) => `[${a.join(", ")}]`;
console.log("Subset sum (dynamic programming)");
const args = process.argv.slice(2).map(Number);
const x = [8, 6, 7, 5, 3, 10, 9];
const cases = args.length > 1 ? [[args.slice(1), args[0]]] : [[x, 15], [x, 5], [x, 4], [x, 48], [x, 49], [[], 0]];
for (const [xs, t] of cases) {
  const s = subsetSum(xs, t);
  console.log(`X=${fmt(xs)} T=${t}: ${s === null ? "no subset" : fmt(s)}`);
}
if (args.length <= 1) {
  const big = Array.from({ length: 40 }, (_, i) => ((i * 37) % 101) + 1);
  for (const t of [1000, 2023]) {
    const s = subsetSum(big, t);
    const shown = s === null ? "no subset" : `${s.length} elements, sum ${s.reduce((a, b) => a + b, 0)}`;
    console.log(`n=40 T=${t}: ${shown} (${41 * (t + 1)} table cells)`);
  }
}

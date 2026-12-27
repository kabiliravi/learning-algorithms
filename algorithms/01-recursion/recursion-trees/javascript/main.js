// Recursion trees: evaluate T(n) = a T(n/2) + n^c exactly and compare level sums
// with the closed form (Erickson, Algorithms, Section 1.7).
// Usage: node main.js [K]   -- also checks n = 2^0 .. 2^K (default 20).

const RECURRENCES = [
  [2, 1, "T(n) = 2 T(n/2) + n    equal levels      -> Theta(n log n)", (n, k) => n * k + n],
  [1, 1, "T(n) = 1 T(n/2) + n    decreasing levels -> Theta(n)", (n, k) => 2 * n - 1],
  [2, 2, "T(n) = 2 T(n/2) + n^2  decreasing levels -> Theta(n^2)", (n, k) => 2 * n * n - n],
  [4, 1, "T(n) = 4 T(n/2) + n    increasing levels -> Theta(n^2)", (n, k) => 2 * n * n - n],
  [3, 1, "T(n) = 3 T(n/2) + n    increasing levels -> Theta(n^lg 3)", (n, k) => 3 * 3 ** k - 2 * n],
];

// Direct recursive evaluation with T(1) = 1.
const T = (a, c, n) => (n === 1 ? 1 : a * T(a, c, n / 2) + n ** c);

// Sum of the work at each depth of the recursion tree.
function levelSums(a, c, n) {
  const sums = [];
  let nodes = 1, size = n;
  while (size > 1) {
    sums.push(nodes * size ** c); // a^d nodes, each doing (n/2^d)^c work
    nodes *= a; size /= 2;
  }
  sums.push(nodes); // a^L leaves, each T(1) = 1
  return sums;
}

const kmax = process.argv[2] ? Number(process.argv[2]) : 20;
console.log("Recursion trees, T(1) = 1, n a power of 2");
for (const [a, c, desc, closed] of RECURRENCES) {
  console.log(desc);
  const sums = levelSums(a, c, 16);
  console.log(`  level sums for n = 16: ${sums.join(" ")} (total ${sums.reduce((x, y) => x + y, 0)})`);
  let ok = true;
  for (let k = 0; k <= kmax; k++) if (T(a, c, 2 ** k) !== closed(2 ** k, k)) ok = false;
  console.log(`  T(16) = ${T(a, c, 16)}; closed form matches for n = 2^0..2^${kmax}: ${ok ? "yes" : "no"}`);
}

// Linear-time selection: Quickselect with median-of-medians pivots
// (Blum, Floyd, Pratt, Rivest, Tarjan; Erickson, Algorithms, Section 1.8).
// Usage: node main.js K N1 N2 ...   -- prints the K-th smallest (1-based) of the numbers.

let calls = 0; // number of MOMSELECT calls
const sorted = (a) => [...a].sort((x, y) => x - y);

function momSelect(a, k) {
  calls++;
  const n = a.length;
  if (n <= 25) return sorted(a)[k - 1]; // brute force small inputs
  const medians = [];
  for (let i = 0; i < n; i += 5) {
    const g = sorted(a.slice(i, i + 5));
    medians.push(g[Math.floor(g.length / 2)]); // median of each block of five
  }
  const mom = momSelect(medians, Math.floor(medians.length / 2)); // pivot
  const less = a.filter((x) => x < mom), equal = a.filter((x) => x === mom), greater = a.filter((x) => x > mom);
  if (k <= less.length) return momSelect(less, k);
  if (k <= less.length + equal.length) return mom;
  return momSelect(greater, k - less.length - equal.length);
}

console.log("Median-of-medians selection");
const args = process.argv.slice(2).map(Number);
if (args.length > 1) {
  console.log(`${args[0]}-th smallest = ${momSelect(args.slice(1), args[0])}`);
} else {
  const small = [3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5];
  const ranks = small.map((_, i) => momSelect(small, i + 1));
  console.log(`[${small.join(", ")}] by rank: [${ranks.join(", ")}]`);
  const a = Array.from({ length: 1000 }, (_, i) => (i * 7919 + 13) % 10007);
  const s = sorted(a);
  for (const k of [1, 250, 500, 501, 1000]) {
    calls = 0;
    const v = momSelect(a, k);
    console.log(`n=1000 k=${k}: ${v} (sorted check ${s[k - 1]}, ${calls} calls)`);
  }
}

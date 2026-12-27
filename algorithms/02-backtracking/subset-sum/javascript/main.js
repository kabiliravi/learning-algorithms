// Subset Sum by backtracking (Erickson, Algorithms, Section 2.3).
// Usage: node main.js T X1 X2 ...   -- is there a subset of the X's that sums to T?

let calls = 0;

// Return a subset of x[i..] summing to t, or null. Elements are positive.
function subsetSum(x, i, t) {
  calls++;
  if (t === 0) return [];
  if (t < 0 || i === x.length) return null;
  const withX = subsetSum(x, i + 1, t - x[i]); // include x[i] ...
  if (withX !== null) return [x[i], ...withX];
  return subsetSum(x, i + 1, t); // ... or exclude it
}

console.log("Subset sum (backtracking)");
const args = process.argv.slice(2).map(Number);
const x = [8, 6, 7, 5, 3, 10, 9];
const cases = args.length > 1 ? [[args.slice(1), args[0]]] : [[x, 15], [x, 5], [x, 4], [x, 48], [x, 49], [[], 0]];
for (const [xs, t] of cases) {
  calls = 0;
  const s = subsetSum(xs, 0, t);
  console.log(`X=[${xs.join(", ")}] T=${t}: ${s === null ? "no subset" : `[${s.join(", ")}]`} (${calls} calls)`);
}

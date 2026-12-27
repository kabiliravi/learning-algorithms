// Mergesort (Erickson, Algorithms, Section 1.4).
// Usage: node main.js [N1 N2 ...]   -- sorts the given integers (default: built-in samples).

function merge(a, lo, mid, hi) {
  // Merge sorted a[lo..mid) and a[mid..hi).
  const b = [];
  let i = lo, j = mid;
  for (let k = lo; k < hi; k++) {
    if (j >= hi) b.push(a[i++]);
    else if (i >= mid) b.push(a[j++]);
    else if (a[i] <= a[j]) b.push(a[i++]); // <= keeps the sort stable
    else b.push(a[j++]);
  }
  for (let k = lo; k < hi; k++) a[k] = b[k - lo];
}

function mergeSort(a, lo = 0, hi = a.length) {
  if (hi - lo > 1) {
    const mid = Math.floor((lo + hi) / 2);
    mergeSort(a, lo, mid); // recursion fairy sorts each half
    mergeSort(a, mid, hi);
    merge(a, lo, mid, hi);
  }
}

const fmt = (a) => `[${a.join(", ")}]`;
const args = process.argv.slice(2);
const samples = args.length ? [args.map(Number)]
  : [[38, 27, 43, 3, 9, 82, 10], [5, 4, 3, 2, 1], [], [42], [3, -1, 3, 0, -1, 2]];
console.log("Mergesort");
for (const s of samples) {
  const a = [...s];
  mergeSort(a);
  console.log(`${fmt(s)} -> ${fmt(a)}`);
}

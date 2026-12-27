// Quicksort with Lomuto-style partition (Erickson, Algorithms, Section 1.5).
// Usage: node main.js [N1 N2 ...]   -- sorts the given integers (default: built-in samples).

function partition(a, lo, hi, p) {
  [a[p], a[hi]] = [a[hi], a[p]]; // move the pivot to the end
  const pivot = a[hi];
  let small = lo - 1;            // a[lo..small] < pivot
  for (let i = lo; i < hi; i++) {
    if (a[i] < pivot) {
      small++;
      [a[small], a[i]] = [a[i], a[small]];
    }
  }
  [a[small + 1], a[hi]] = [a[hi], a[small + 1]];
  return small + 1;
}

function quickSort(a, lo = 0, hi = a.length - 1) {
  if (lo < hi) {
    const p = lo + Math.floor((hi - lo) / 2); // middle element as pivot
    const r = partition(a, lo, hi, p);
    quickSort(a, lo, r - 1);
    quickSort(a, r + 1, hi);
  }
}

const fmt = (a) => `[${a.join(", ")}]`;
const args = process.argv.slice(2);
const samples = args.length ? [args.map(Number)]
  : [[38, 27, 43, 3, 9, 82, 10], [5, 4, 3, 2, 1], [], [42], [3, -1, 3, 0, -1, 2]];
console.log("Quicksort");
for (const s of samples) {
  const a = [...s];
  quickSort(a);
  console.log(`${fmt(s)} -> ${fmt(a)}`);
}
const a = [38, 27, 43, 3, 9, 82, 10];
const r = partition(a, 0, a.length - 1, 0);
console.log(`partition around 38 -> ${fmt(a)}, pivot at index ${r}`);

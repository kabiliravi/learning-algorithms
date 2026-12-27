// Longest increasing subsequence by dynamic programming, both recurrences
// (Erickson, Algorithms, Section 3.6).
// Usage: node main.js [N1 N2 ...]

// First recurrence ('is this next?'): LISbigger[i][j] over all O(n^2) pairs i < j.
function lisBiggerTable(a) {
  const b = [-Infinity, ...a], n = a.length; // b[0] is the -infinity sentinel
  const t = Array.from({ length: n + 1 }, () => new Array(n + 2).fill(0));
  for (let j = n; j >= 1; j--) { // fill columns right to left
    for (let i = 0; i < j; i++) {
      const skip = t[i][j + 1];
      t[i][j] = b[i] < b[j] ? Math.max(skip, 1 + t[j][j + 1]) : skip;
    }
  }
  return t[0][1];
}

// Second recurrence ('what's next?'): LISfirst[i]; also reconstructs one LIS.
function lisFirstTable(a) {
  const b = [-Infinity, ...a], n = a.length;
  const first = new Array(n + 1).fill(0);
  for (let i = n; i >= 0; i--) {
    let best = 0;
    for (let j = i + 1; j <= n; j++) if (b[j] > b[i]) best = Math.max(best, first[j]);
    first[i] = 1 + best;
  }
  const seq = [];
  let i = 0;
  while (first[i] > 1) {
    let j = i + 1;
    while (!(b[j] > b[i] && first[j] === first[i] - 1)) j++;
    seq.push(b[j]);
    i = j;
  }
  return [first[0] - 1, seq];
}

const fmt = (a) => `[${a.join(", ")}]`;
console.log("Longest increasing subsequence (dynamic programming)");
const args = process.argv.slice(2);
const samples = args.length ? [args.map(Number)]
  : [[3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5, 8, 9, 7], [5, 4, 3, 2, 1], [1, 2, 3, 4, 5, 6, 7, 8], [7], []];
for (const a of samples) {
  const [y, seq] = lisFirstTable(a);
  console.log(`${fmt(a)}: LIS length ${lisBiggerTable(a)} = ${y}, one LIS: ${fmt(seq)}`);
}
if (!args.length) {
  const a = Array.from({ length: 1000 }, (_, i) => (i * 7919 + 13) % 10007);
  const [y, seq] = lisFirstTable(a);
  console.log(`n=1000 pseudo-random: LIS length ${lisBiggerTable(a)} = ${y}, starts ${fmt(seq.slice(0, 5))}`);
}

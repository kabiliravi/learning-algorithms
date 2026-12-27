// Longest increasing subsequence by backtracking, two formulations
// (Erickson, Algorithms, Sections 2.6 and 2.7).
// Usage: node main.js [N1 N2 ...]   -- length of the LIS of the given integers.

let calls = 0;

// 'Is this next?': LIS of a[j..] whose elements all exceed a[i] (i = -1 means -infinity).
function lisBigger(a, i, j) {
  calls++;
  if (j === a.length) return 0;
  const skip = lisBigger(a, i, j + 1);
  if (i === -1 || a[j] > a[i]) return Math.max(skip, 1 + lisBigger(a, j, j + 1));
  return skip;
}

// 'What's next?': length of the longest increasing subsequence that starts with a[i].
function lisFirst(a, i) {
  calls++;
  let best = 0;
  for (let j = i + 1; j < a.length; j++) if (i === -1 || a[j] > a[i]) best = Math.max(best, lisFirst(a, j));
  return 1 + best;
}

console.log("Longest increasing subsequence (backtracking)");
const args = process.argv.slice(2);
const samples = args.length ? [args.map(Number)]
  : [[3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5, 8, 9, 7], [5, 4, 3, 2, 1], [1, 2, 3, 4, 5, 6, 7, 8], [7], []];
for (const a of samples) {
  calls = 0;
  const x = lisBigger(a, -1, 0), c1 = calls;
  calls = 0;
  const y = lisFirst(a, -1) - 1, c2 = calls; // the -infinity sentinel is not part of the answer
  console.log(`[${a.join(", ")}]: LIS length ${x} (is-this-next ${c1} calls) = ${y} (what's-next ${c2} calls)`);
}

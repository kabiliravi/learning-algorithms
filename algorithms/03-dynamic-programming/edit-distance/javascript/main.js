// Edit distance (Levenshtein) by dynamic programming (Erickson, Algorithms, Section 3.7).
// Usage: node main.js [A B]   -- prints the distance and an optimal alignment.

// e[i][j] = minimum insertions + deletions + substitutions turning a[:i] into b[:j].
function editDistance(a, b) {
  const m = a.length, n = b.length;
  const e = Array.from({ length: m + 1 }, () => new Array(n + 1).fill(0));
  for (let i = 0; i <= m; i++) e[i][0] = i;
  for (let j = 0; j <= n; j++) e[0][j] = j;
  for (let i = 1; i <= m; i++) { // row-major order: up, left and diagonal are ready
    for (let j = 1; j <= n; j++) {
      e[i][j] = Math.min(e[i][j - 1] + 1, e[i - 1][j] + 1, e[i - 1][j - 1] + (a[i - 1] !== b[j - 1] ? 1 : 0));
    }
  }
  return e;
}

// Walk back from (m, n), preferring diagonal, then deletion, then insertion.
function alignment(a, b, e) {
  const top = [], bot = [];
  let i = a.length, j = b.length;
  while (i > 0 || j > 0) {
    if (i > 0 && j > 0 && e[i][j] === e[i - 1][j - 1] + (a[i - 1] !== b[j - 1] ? 1 : 0)) {
      top.push(a[--i]); bot.push(b[--j]);
    } else if (i > 0 && e[i][j] === e[i - 1][j] + 1) {
      top.push(a[--i]); bot.push("-");
    } else {
      top.push("-"); bot.push(b[--j]);
    }
  }
  return [top.reverse().join(""), bot.reverse().join("")];
}

function printTable(a, b, e) {
  console.log("      " + [...b].map((c) => c.padStart(3)).join(""));
  for (let i = 0; i <= a.length; i++) {
    console.log((i > 0 ? a[i - 1] : "").padStart(3) + e[i].map((v) => String(v).padStart(3)).join(""));
  }
}

console.log("Edit distance");
const args = process.argv.slice(2);
const pairs = args.length === 2 ? [[args[0], args[1]]]
  : [["FOOD", "MONEY"], ["ALGORITHM", "ALTRUISTIC"], ["KITTEN", "SITTING"], ["", "ABC"]];
pairs.forEach(([a, b], t) => {
  const e = editDistance(a, b);
  const [top, bot] = alignment(a, b, e);
  console.log(`${a} -> ${b}: distance ${e[a.length][b.length]}`);
  console.log(`  ${top}\n  ${bot}`);
  if (t === 0) printTable(a, b, e);
});

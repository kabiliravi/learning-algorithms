// N Queens by backtracking (Erickson, Algorithms, Section 2.1).
// Usage: node main.js [N]   -- counts solutions for N (default 8) and prints the first one.

function placeQueens(q, r, n, solutions) {
  // q[0..r-1] holds legal queens in rows 0..r-1; try every column for row r.
  if (r === n) { solutions.push([...q]); return; }
  for (let j = 0; j < n; j++) {
    let legal = true;
    for (let i = 0; i < r; i++) {
      if (q[i] === j || q[i] === j + r - i || q[i] === j - r + i) { legal = false; break; }
    }
    if (legal) { q[r] = j; placeQueens(q, r + 1, n, solutions); }
  }
}

const n = process.argv[2] ? Number(process.argv[2]) : 8;
console.log("N Queens");
for (let k = 1; k <= 10; k++) {
  const sols = [];
  placeQueens(new Array(k).fill(0), 0, k, sols);
  console.log(`n=${k}: ${sols.length} solutions`);
}
const sols = [];
placeQueens(new Array(n).fill(0), 0, n, sols);
if (sols.length) {
  const first = sols[0];
  console.log(`first solution for n=${n} (column of the queen in each row, 1-based): [${first.map((c) => c + 1).join(", ")}]`);
  for (const c of first) console.log(Array.from({ length: n }, (_, j) => (j === c ? "Q" : ".")).join(" "));
}

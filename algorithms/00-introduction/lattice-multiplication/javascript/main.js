// Lattice multiplication (Erickson, Algorithms, Section 0.2).
// Usage: node main.js [X Y]   -- X and Y are non-negative decimal integers.

function latticeMultiply(a, b) {
  const x = [...a].reverse().map(Number); // x[i] is the digit of 10^i
  const y = [...b].reverse().map(Number);
  const m = x.length, n = y.length;
  const z = new Array(m + n).fill(0);
  let hold = 0;
  for (let k = 0; k < m + n; k++) {        // one diagonal per output digit
    for (let i = 0; i < m; i++) {
      const j = k - i;
      if (j >= 0 && j < n) hold += x[i] * y[j];
    }
    z[k] = hold % 10;
    hold = Math.floor(hold / 10);           // carry into the next diagonal
  }
  while (z.length > 1 && z[z.length - 1] === 0) z.pop();
  return z.reverse().join("");
}

console.log("Lattice multiplication");
const args = process.argv.slice(2);
const pairs = args.length === 2 ? [[args[0], args[1]]]
  : [["934", "314"], ["1234", "5678"], ["0", "99"], ["99999999999999999999", "99999999999999999999"]];
for (const [a, b] of pairs) console.log(`${a} x ${b} = ${latticeMultiply(a, b)}`);

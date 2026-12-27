// Satisfiability by brute force: try all 2^n assignments (Erickson, Algorithms, Sections 12.5-12.6).
// Usage: node main.js   -- checks two built-in CNF formulas.
// Literals are +i for x_i and -i for NOT x_i. A satisfying assignment is an NP certificate.

const FORMULAS = [
  [4, [[1, -2, 3], [-1, 2], [2, 3, -4], [-3, -1], [4, -2]]],
  [2, [[1, 2], [-1, 2], [1, -2], [-1, -2]]],
];
const lit = (l) => (l > 0 ? `x${l}` : `!x${-l}`);
const show = (clauses) => clauses.map((c) => "(" + c.map(lit).join(" | ") + ")").join(" & ");
const satisfies = (bits, clauses) => clauses.every((c) => c.some((l) => bits[Math.abs(l)] === (l > 0 ? 1 : 0)));

for (const [n, clauses] of FORMULAS) {
  console.log(`formula over ${n} variables: ${show(clauses)}`);
  let count = 0, first = null;
  for (let mask = 0; mask < 1 << n; mask++) {
    const bits = [0];
    for (let i = 1; i <= n; i++) bits.push((mask >> (n - i)) & 1); // x1 is the high bit
    if (satisfies(bits, clauses)) { count++; if (first === null) first = bits; }
  }
  console.log(`  ${count} of ${1 << n} assignments satisfy it`);
  if (first === null) console.log("  UNSATISFIABLE");
  else console.log("  first satisfying assignment: " + [...Array(n).keys()].map((i) => `x${i + 1}=${first[i + 1]}`).join(" "));
}

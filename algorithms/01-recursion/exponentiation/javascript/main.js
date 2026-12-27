// Exponentiation: SlowPower vs Pingala's (divide and conquer) vs Peasant (repeated squaring)
// (Erickson, Algorithms, Section 1.10). Computes a^n mod P with P = 1_000_000_007.
// Usage: node main.js [A N]   -- computes A^N mod P (N >= 1).

const P = 1000000007n;
let mults = 0; // multiplications performed

function mul(x, y) { mults++; return (x * y) % P; }

function slowPower(a, n) {
  let x = a;
  for (let i = 1; i < n; i++) x = mul(x, a);
  return x;
}

function pingalaPower(a, n) { // a^n = (a^(n/2))^2, times a if n is odd
  if (n === 1) return a;
  const x = pingalaPower(a, Math.floor(n / 2));
  return n % 2 === 0 ? mul(x, x) : mul(mul(x, x), a);
}

function peasantPower(a, n) { // a^n = (a^2)^(n/2), times a if n is odd
  if (n === 1) return a;
  if (n % 2 === 0) return peasantPower(mul(a, a), n / 2);
  return mul(peasantPower(mul(a, a), Math.floor(n / 2)), a);
}

console.log(`Exponentiation mod ${P}`);
const args = process.argv.slice(2);
const cases = args.length === 2 ? [[BigInt(args[0]), Number(args[1])]]
  : [[3n, 13], [2n, 100], [5n, 1], [7n, 1000000], [123456789n, 1000000006]];
for (const [a, n] of cases) {
  mults = 0;
  const r1 = pingalaPower(a % P, n), m1 = mults;
  mults = 0;
  const r2 = peasantPower(a % P, n), m2 = mults;
  let slow = "skipped";
  if (n <= 1000000) {
    mults = 0;
    if (slowPower(a % P, n) !== r1) throw new Error("mismatch");
    slow = String(mults);
  }
  if (r1 !== r2) throw new Error("mismatch");
  console.log(`${a}^${n} = ${r1} | multiplications: slow ${slow}, pingala ${m1}, peasant ${m2}`);
}

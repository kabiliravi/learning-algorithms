// Peasant multiplication / duplation and mediation (Erickson, Algorithms, Section 0.2).
// Usage: node main.js [X Y]   -- X and Y are non-negative integers.

function peasantMultiply(x, y, trace) {
  let prod = 0n;
  x = BigInt(x); y = BigInt(y);
  while (x > 0n) {
    const odd = x % 2n === 1n;
    if (odd) prod += y;
    if (trace) console.log(`  x=${String(x).padEnd(6)} y=${String(y).padEnd(8)} ${odd ? "odd -> add" : "even"}  prod=${prod}`);
    x /= 2n;   // mediation: halve (BigInt division truncates)
    y += y;    // duplation: double
  }
  return prod;
}

console.log("Peasant multiplication (duplation and mediation)");
const a = process.argv.slice(2);
const pairs = a.length === 2 ? [[a[0], a[1]]] : [[123, 456], [0, 7], [1, 99], [65535, 65537]];
pairs.forEach(([x, y], t) => {
  const p = peasantMultiply(x, y, t === 0);
  console.log(`${x} x ${y} = ${p}`);
});

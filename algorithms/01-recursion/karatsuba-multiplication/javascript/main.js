// Karatsuba fast multiplication on decimal digit arrays (Erickson, Algorithms, Section 1.9).
// Usage: node main.js [X Y]   -- multiplies two non-negative decimal integers.
// Digits are stored little-endian: d[0] is the ones digit.

let count = 0; // single-digit multiplications performed

function trim(a) { while (a.length > 1 && a[a.length - 1] === 0) a.pop(); return a; }

function add(a, b) {
  const out = [];
  let carry = 0;
  for (let i = 0; i <= Math.max(a.length, b.length); i++) {
    const s = (a[i] || 0) + (b[i] || 0) + carry;
    out.push(s % 10);
    carry = Math.floor(s / 10);
  }
  return trim(out);
}

function sub(a, b) { // a - b, assuming a >= b
  const out = [];
  let borrow = 0;
  for (let i = 0; i < a.length; i++) {
    let s = a[i] - (b[i] || 0) - borrow;
    borrow = s < 0 ? 1 : 0;
    out.push(s + 10 * borrow);
  }
  return trim(out);
}

const shift = (a, k) => new Array(k).fill(0).concat(a); // multiply by 10^k

function karatsuba(x, y) {
  const n = Math.max(x.length, y.length);
  x = x.concat(new Array(n - x.length).fill(0));
  y = y.concat(new Array(n - y.length).fill(0));
  if (n === 1) {
    count++;
    const p = x[0] * y[0];
    return trim([p % 10, Math.floor(p / 10)]);
  }
  const m = Math.floor(n / 2);
  const x0 = x.slice(0, m), x1 = x.slice(m), y0 = y.slice(0, m), y1 = y.slice(m); // x = x1*10^m + x0
  const a = karatsuba(x1, y1);
  const b = karatsuba(x0, y0);
  const c = karatsuba(add(x0, x1), add(y0, y1));
  const e = sub(sub(c, a), b); // e = x1*y0 + x0*y1
  return add(add(shift(a, 2 * m), shift(e, m)), b);
}

const toDigits = (s) => [...s].reverse().map(Number);
const toStr = (d) => [...d].reverse().join("");

console.log("Karatsuba multiplication");
const args = process.argv.slice(2);
const pairs = args.length === 2 ? [[args[0], args[1]]] : [["1234", "5678"], ["0", "12345"],
  ["3141592653589793238462643383279", "2718281828459045235360287471352"]];
for (const [a, b] of pairs) {
  count = 0;
  const p = toStr(karatsuba(toDigits(a), toDigits(b)));
  console.log(`${a} x ${b} = ${p} (${count} digit products)`);
}
if (args.length !== 2) {
  console.log("digits n | Karatsuba digit products | schoolbook n^2");
  for (const n of [1, 2, 4, 8, 16, 32, 64, 128, 256]) {
    const x = Array.from({ length: n }, (_, i) => (i * 7 + 3) % 10);
    const y = Array.from({ length: n }, (_, i) => (i * 3 + 1) % 10);
    count = 0;
    karatsuba(x, y);
    console.log(`${String(n).padStart(8)} | ${String(count).padStart(24)} | ${String(n * n).padStart(14)}`);
  }
}

// Fibonacci numbers: backtracking vs memoization vs dynamic programming vs matrix powers
// (Erickson, Algorithms, Sections 3.1 and 3.2).
// Usage: node main.js [N]   -- 0 <= N <= 92. BigInt keeps large values exact.

let calls = 0, mults = 0;

function recFibo(n) { calls++; return n < 2 ? n : recFibo(n - 1) + recFibo(n - 2); }

function memFibo(n, memo) {
  if (n < 2) return BigInt(n);
  if (!memo.has(n)) memo.set(n, memFibo(n - 1, memo) + memFibo(n - 2, memo));
  return memo.get(n);
}

function iterFibo(n) {
  const f = new Array(n + 2).fill(0n);
  f[1] = 1n;
  for (let i = 2; i <= n; i++) f[i] = f[i - 1] + f[i - 2];
  return f[n];
}

function iterFibo2(n) { // remember only the last two values
  let prev = 1n, curr = 0n;
  for (let i = 0; i < n; i++) [prev, curr] = [curr, prev + curr];
  return curr;
}

function matMul(a, b) {
  mults++;
  return [[a[0][0] * b[0][0] + a[0][1] * b[1][0], a[0][0] * b[0][1] + a[0][1] * b[1][1]],
    [a[1][0] * b[0][0] + a[1][1] * b[1][0], a[1][0] * b[0][1] + a[1][1] * b[1][1]]];
}

function matPow(m, n) { // m^n, n >= 1, by repeated squaring
  if (n === 1) return m;
  const half = matPow(m, Math.floor(n / 2));
  const sq = matMul(half, half);
  return n % 2 === 0 ? sq : matMul(sq, m);
}

// [[0,1],[1,1]]^n = [[F(n-1), F(n)], [F(n), F(n+1)]]
const fastFibo = (n) => (n === 0 ? 0n : matPow([[0n, 1n], [1n, 1n]], n)[0][1]);

const n = process.argv[2] ? Number(process.argv[2]) : 90;
console.log("Fibonacci numbers");
console.log("   n | F(n)  | RECFIBO calls");
for (const k of [0, 1, 2, 5, 10, 15, 20, 25]) {
  calls = 0;
  const f = recFibo(k);
  console.log(`${String(k).padStart(4)} | ${String(f).padEnd(5)} | ${calls}`);
}
const memo = new Map();
console.log(`MEMFIBO(${n})   = ${memFibo(n, memo)} (${memo.size} memo entries)`);
console.log(`ITERFIBO(${n})  = ${iterFibo(n)}`);
console.log(`ITERFIBO2(${n}) = ${iterFibo2(n)}`);
mults = 0;
console.log(`FASTFIBO(${n})  = ${fastFibo(n)} (${mults} 2x2 matrix multiplications)`);

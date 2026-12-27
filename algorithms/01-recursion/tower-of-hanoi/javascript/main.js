// Tower of Hanoi (Erickson, Algorithms, Section 1.3).
// Usage: node main.js [N]   -- prints the moves for N disks (default 3).

function hanoi(n, src, dst, tmp, moves) {
  if (n > 0) {
    hanoi(n - 1, src, tmp, dst, moves); // move the n-1 smaller disks out of the way
    moves.push([n, src, dst]);          // move the largest disk
    hanoi(n - 1, tmp, dst, src, moves); // move the smaller disks back on top
  }
}

const n = process.argv[2] ? Number(process.argv[2]) : 3;
const moves = [];
hanoi(n, "A", "C", "B", moves);
console.log(`Tower of Hanoi with ${n} disks: ${moves.length} moves`);
for (const [disk, src, dst] of moves.slice(0, 32)) console.log(`  move disk ${disk} from ${src} to ${dst}`);
if (moves.length > 32) console.log("  ...");
for (let k = 1; k <= 10; k++) {
  const m = [];
  hanoi(k, "A", "C", "B", m);
  console.log(`T(${k}) = ${m.length} = 2^${k} - 1`);
}

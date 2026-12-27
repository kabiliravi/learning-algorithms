// Storing files on tape: greedy order by length / frequency ratio (Erickson, Algorithms, Section 4.1).
// Usage: node main.js L1 F1 L2 F2 ...   -- length and access frequency of each file.

// Total access cost: sum over files k of F[k] * (length of everything up to and including k).
function cost(order, length, freq) {
  let total = 0, pos = 0;
  for (const k of order) { pos += length[k]; total += freq[k] * pos; }
  return total;
}

// Sort by increasing L/F, comparing L[i]*F[j] with L[j]*F[i] to stay in integers.
function greedyOrder(length, freq) {
  return [...length.keys()].sort((i, j) => {
    const a = length[i] * freq[j], b = length[j] * freq[i];
    return a < b ? -1 : a > b ? 1 : i - j;
  });
}

// Try every permutation to confirm the greedy order is optimal.
function bruteForce(length, freq, prefix, used) {
  const n = length.length;
  if (prefix.length === n) return cost(prefix, length, freq);
  let best = Infinity;
  for (let k = 0; k < n; k++) {
    if (!used[k]) {
      used[k] = true; prefix.push(k);
      best = Math.min(best, bruteForce(length, freq, prefix, used));
      prefix.pop(); used[k] = false;
    }
  }
  return best;
}

console.log("Storing files on tape");
const v = process.argv.slice(2).map(Number);
const cases = v.length > 1 ? [[v.filter((_, i) => i % 2 === 0), v.filter((_, i) => i % 2 === 1)]]
  : [[[8, 3, 5, 2, 7, 4], [1, 1, 1, 1, 1, 1]], [[8, 3, 5, 2, 7, 4], [9, 1, 4, 1, 6, 2]]];
const fmt = (a) => `[${a.join(", ")}]`;
for (const [length, freq] of cases) {
  const n = length.length, order = greedyOrder(length, freq);
  const best = bruteForce(length, freq, [], new Array(n).fill(false));
  console.log(`lengths ${fmt(length)} frequencies ${fmt(freq)}`);
  console.log(`  given order cost ${cost([...length.keys()], length, freq)}`);
  console.log(`  greedy order ${fmt(order)} cost ${cost(order, length, freq)}; brute-force optimum ${best}`);
}

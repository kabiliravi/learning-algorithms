// Scheduling classes (interval scheduling): greedy by earliest finish time
// (Erickson, Algorithms, Section 4.2).
// Usage: node main.js S1 F1 S2 F2 ...   -- start and finish times of each class (closed intervals).

const DEFAULT = [[1, 4], [3, 5], [0, 6], [5, 7], [3, 9], [5, 9], [6, 10], [8, 11], [8, 12], [2, 14], [12, 16]];

// Repeatedly take the class that finishes first among those compatible with the last one taken.
function greedySchedule(classes) {
  const order = [...classes.keys()].sort((i, j) => classes[i][1] - classes[j][1]); // stable sort
  const chosen = [];
  for (const i of order) {
    if (!chosen.length || classes[i][0] > classes[chosen[chosen.length - 1]][1]) chosen.push(i);
  }
  return chosen;
}

// Largest set of pairwise disjoint classes, checking all 2^n subsets.
function bruteForce(classes) {
  const n = classes.length;
  let best = 0;
  for (let mask = 0; mask < 1 << n; mask++) {
    const chosen = classes.filter((_, i) => (mask >> i) & 1).sort((a, b) => a[0] - b[0]);
    let ok = true;
    for (let k = 1; k < chosen.length; k++) if (chosen[k][0] <= chosen[k - 1][1]) ok = false;
    if (ok) best = Math.max(best, chosen.length);
  }
  return best;
}

const v = process.argv.slice(2).map(Number);
const classes = v.length > 1 ? v.filter((_, i) => i % 2 === 0).map((s, i) => [s, v[2 * i + 1]]) : DEFAULT;
console.log("Class scheduling (earliest finish time first)");
console.log("classes: " + classes.map(([s, f], i) => `${i}:[${s},${f}]`).join(" "));
const chosen = greedySchedule(classes);
console.log("greedy picks: " + chosen.map((i) => `${i}:[${classes[i][0]},${classes[i][1]}]`).join(" "));
console.log(`greedy count ${chosen.length}, brute-force maximum ${bruteForce(classes)}`);

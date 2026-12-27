// Huntington-Hill congressional apportionment (Erickson, Algorithms, Section 0.3).
// Usage: node main.js [R]   -- R = total number of seats (default 30).

const STATES = ["Alpha", "Bravo", "Charlie", "Delta", "Echo", "Foxtrot"];
const POP = [4802982, 721523, 6392017, 2915918, 37253956, 1052567];

const priority = (pop, reps) => pop / Math.sqrt(reps * (reps + 1)); // P / sqrt(r(r+1))

function apportion(pop, seats, log) {
  const n = pop.length;
  const rep = new Array(n).fill(1); // every state gets its first representative
  for (let seat = n + 1; seat <= seats; seat++) {
    let best = 0; // EXTRACTMAX by linear scan (ties -> lowest index)
    for (let s = 1; s < n; s++) if (priority(pop[s], rep[s]) > priority(pop[best], rep[best])) best = s;
    if (log) console.log(`  seat ${String(seat).padStart(2)} -> ${STATES[best].padEnd(8)} priority ${Math.floor(priority(pop[best], rep[best]))}`);
    rep[best]++;
  }
  return rep;
}

const seats = process.argv[2] ? Number(process.argv[2]) : 30;
console.log(`Huntington-Hill apportionment of ${seats} seats`);
const rep = apportion(POP, seats, true);
const total = POP.reduce((a, b) => a + b, 0);
STATES.forEach((name, i) => {
  const quota = (BigInt(POP[i]) * BigInt(seats) * 1000n) / BigInt(total); // exact quota x 1000
  const frac = String(quota % 1000n).padStart(3, "0");
  console.log(`${name.padEnd(8)} pop ${String(POP[i]).padStart(9)} quota ${quota / 1000n}.${frac} seats ${rep[i]}`);
});

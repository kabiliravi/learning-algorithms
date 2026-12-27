// Maximum bipartite matching via maximum flow (Erickson, Algorithms, Section 11.3).
// Usage: node main.js   -- matches workers to jobs they are qualified for.
// Network: s -> each worker (cap 1), worker -> qualified job (cap 1), each job -> t (cap 1).

const WORKERS = ["Ana", "Ben", "Cai", "Dee"];
const JOBS = ["cook", "driver", "medic", "pilot"];
const CAN_DO = [[0, 0], [0, 1], [1, 0], [2, 0], [2, 1], [3, 2], [3, 3]];
function maxFlow(cap, s, t) { // Edmonds-Karp on a capacity matrix; cap becomes the residual matrix
  const n = cap.length;
  let total = 0;
  for (;;) {
    const parent = new Array(n).fill(-1);
    parent[s] = s;
    const queue = [s];
    for (let h = 0; h < queue.length; h++) {
      const u = queue[h];
      for (let v = 0; v < n; v++) if (cap[u][v] > 0 && parent[v] === -1) { parent[v] = u; queue.push(v); }
    }
    if (parent[t] === -1) return total;
    let b = Infinity;
    for (let v = t; v !== s; v = parent[v]) b = Math.min(b, cap[parent[v]][v]);
    for (let v = t; v !== s; v = parent[v]) { cap[parent[v]][v] -= b; cap[v][parent[v]] += b; }
    total += b;
  }
}
function reachable(cap, s) { // vertices reachable from s in the residual graph (the source side of a min cut)
  const reach = new Array(cap.length).fill(false), stack = [s];
  reach[s] = true;
  while (stack.length) {
    const u = stack.pop();
    for (let v = 0; v < cap.length; v++) if (cap[u][v] > 0 && !reach[v]) { reach[v] = true; stack.push(v); }
  }
  return reach;
}
const matrix = (n) => Array.from({ length: n }, () => new Array(n).fill(0));
function walk(flow, from, to) { // follow one unit of flow from "from" to "to", consuming it
  const path = [from];
  for (let u = from; u !== to;) { let v = 0; while (flow[u][v] <= 0) v++; flow[u][v]--; path.push(v); u = v; }
  return path;
}

const nl = WORKERS.length, nr = JOBS.length, n = nl + nr + 2, s = 0, t = n - 1; // workers 1..nl, jobs nl+1..
const cap = matrix(n);
for (let i = 0; i < nl; i++) cap[s][1 + i] = 1;
for (let j = 0; j < nr; j++) cap[1 + nl + j][t] = 1;
for (const [i, j] of CAN_DO) cap[1 + i][1 + nl + j] = 1;
const size = maxFlow(cap, s, t);
console.log(`Bipartite matching: ${nl} workers, ${nr} jobs, ${CAN_DO.length} qualifications`);
console.log(`maximum matching size = ${size}`);
for (const [i, j] of CAN_DO) if (cap[1 + i][1 + nl + j] === 0) console.log(`  ${WORKERS[i]} -> ${JOBS[j]}`);
const unmatched = WORKERS.filter((_, i) => cap[s][1 + i] === 1);
console.log(`unmatched workers: ${unmatched.length ? unmatched.join(", ") : "none"}`);
// Certificate from the minimum cut: reachable workers A have neighborhood N(A) = reachable jobs.
const reach = reachable(cap, s);
const a = WORKERS.filter((_, i) => reach[1 + i]), na = JOBS.filter((_, j) => reach[1 + nl + j]);
console.log(a.length > na.length ? `Hall violation: {${a.join(", ")}} can only do {${na.join(", ")}}, so no perfect matching exists` : "the matching is perfect");

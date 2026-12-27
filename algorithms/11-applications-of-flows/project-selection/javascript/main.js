// Project selection (maximum-weight closure) via minimum cut (Erickson, Algorithms, Section 11.7).
// Usage: node main.js   -- picks the most profitable set of projects closed under prerequisites.
// Network: s -> p (profit) if profit > 0, p -> t (cost) if profit < 0, i -> j (inf) if i needs j.

const NAMES = ["app", "website", "servers", "design", "database", "api", "ads", "license"];
const PROFIT = [8, 6, -4, -3, -5, 2, 1, -3];
const NEEDS = [[0, 2], [0, 3], [1, 3], [1, 4], [5, 4], [6, 7]]; // (i, j): doing i requires doing j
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

const k = NAMES.length, s = k, t = k + 1, n = k + 2;
const big = PROFIT.reduce((a, p) => a + Math.abs(p), 0) + 1;
const cap = matrix(n);
PROFIT.forEach((p, i) => { if (p > 0) cap[s][i] = p; else if (p < 0) cap[i][t] = -p; });
for (const [i, j] of NEEDS) cap[i][j] = big;
const positive = PROFIT.filter((p) => p > 0).reduce((a, b) => a + b, 0);
const cut = maxFlow(cap, s, t);
const reach = reachable(cap, s);
const chosen = [...Array(k).keys()].filter((i) => reach[i]);
const signed = (p) => (p >= 0 ? "+" : "") + p;
console.log("Project selection");
console.log("  " + NAMES.map((nm, i) => `${nm}(${signed(PROFIT[i])})`).join(", "));
console.log("  prerequisites: " + NEEDS.map(([i, j]) => `${NAMES[i]} needs ${NAMES[j]}`).join(", "));
console.log(`positive profit ${positive} - min cut ${cut} = best profit ${positive - cut}`);
console.log(`chosen projects: ${chosen.length ? chosen.map((i) => NAMES[i]).join(", ") : "none"} (profit ${chosen.reduce((a, i) => a + PROFIT[i], 0)})`);

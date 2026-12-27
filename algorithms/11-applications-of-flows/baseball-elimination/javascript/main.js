// Baseball elimination via maximum flow (Erickson, Algorithms, Section 11.6).
// Usage: node main.js   -- tests every team of a built-in division for elimination.
// Network: s -> game{i,j} (g_ij) -> i, j (inf); team i -> t (W[x] + R[x] - W[i]).

const TEAMS = ["NewYork", "Baltimore", "Boston", "Toronto", "Detroit"];
const WINS = [75, 71, 69, 63, 49], LEFT = [28, 28, 27, 27, 27];
const GAMES = [[0, 3, 8, 7, 3], [3, 0, 2, 7, 7], [8, 2, 0, 0, 3], [7, 7, 0, 0, 3], [3, 7, 3, 3, 0]];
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

function check(x) {
  const k = TEAMS.length, best = WINS[x] + LEFT[x], name = TEAMS[x].padEnd(9);
  for (let i = 0; i < k; i++)
    if (WINS[i] > best) { console.log(`  ${name} eliminated trivially: ${TEAMS[i]} already has ${WINS[i]} > ${best} wins`); return; }
  const others = [...Array(k).keys()].filter((i) => i !== x), pairs = [];
  others.forEach((i, a) => others.slice(a + 1).forEach((j) => { if (GAMES[i][j] > 0) pairs.push([i, j]); }));
  const n = 2 + pairs.length + k, s = 0, t = n - 1, team = (i) => 1 + pairs.length + i;
  const big = LEFT.reduce((a, b) => a + b, 0) + 1;
  const cap = matrix(n);
  pairs.forEach(([i, j], g) => { cap[s][1 + g] = GAMES[i][j]; cap[1 + g][team(i)] = big; cap[1 + g][team(j)] = big; });
  for (const i of others) cap[team(i)][t] = best - WINS[i];
  const needed = pairs.reduce((a, [i, j]) => a + GAMES[i][j], 0);
  const flow = maxFlow(cap, s, t);
  if (flow === needed) { console.log(`  ${name} can still win (max ${best} wins; all ${needed} other games fit)`); return; }
  const reach = reachable(cap, s); // certificate: teams on the source side of the minimum cut
  const group = others.filter((i) => reach[team(i)]);
  const w = group.reduce((a, i) => a + WINS[i], 0);
  let g = 0;
  group.forEach((i, a) => group.slice(a + 1).forEach((j) => (g += GAMES[i][j])));
  console.log(`  ${name} eliminated (max ${best} wins; flow ${flow} < ${needed} games)`);
  console.log(`            certificate {${group.map((i) => TEAMS[i]).join(", ")}}: ${w} wins + ${g} games = ${w + g} > ${group.length} x ${best} = ${group.length * best}`);
}

console.log("Baseball elimination");
for (let x = 0; x < TEAMS.length; x++) check(x);

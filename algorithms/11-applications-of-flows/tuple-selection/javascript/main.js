// Tuple selection: exam scheduling with classes, rooms, time slots, and proctors as a
// layered flow network (Erickson, Algorithms, Section 11.4).
// Usage: node main.js   -- schedules a built-in instance.
// Layers: s -> class (1) -> big-enough room (1) -> (room, slot) (1) -> (available proctor, slot) (1)
// -> proctor (1 per slot) -> t (LOAD).

const ENROLL = [30, 60, 45, 20], ROOM_CAP = [50, 70, 25], SLOTS = 2, AVAIL = [[0], [0, 1], [1]], LOAD = 2;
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

const c = ENROLL.length, r = ROOM_CAP.length, p = AVAIL.length;
const cls = (i) => 1 + i, room = (j) => 1 + c + j, rs = (j, k) => 1 + c + r + j * SLOTS + k;
const ps = (q, k) => 1 + c + r + r * SLOTS + q * SLOTS + k, proc = (q) => 1 + c + r + r * SLOTS + p * SLOTS + q;
const n = 1 + c + r + r * SLOTS + p * SLOTS + p + 1, s = 0, t = n - 1;
const cap = matrix(n);
for (let i = 0; i < c; i++) {
  cap[s][cls(i)] = 1;
  for (let j = 0; j < r; j++) if (ROOM_CAP[j] >= ENROLL[i]) cap[cls(i)][room(j)] = 1;
}
for (let j = 0; j < r; j++)
  for (let k = 0; k < SLOTS; k++) {
    cap[room(j)][rs(j, k)] = 1; // room j hosts one exam per slot
    for (let q = 0; q < p; q++) if (AVAIL[q].includes(k)) cap[rs(j, k)][ps(q, k)] = 1;
  }
for (let q = 0; q < p; q++) {
  for (let k = 0; k < SLOTS; k++) cap[ps(q, k)][proc(q)] = 1; // proctor q works one exam per slot
  cap[proc(q)][t] = LOAD;
}
const orig = cap.map((row) => row.slice());
const scheduled = maxFlow(cap, s, t);
const flow = orig.map((row, u) => row.map((x, v) => Math.max(0, x - cap[u][v])));
console.log(`Exam scheduling: ${c} classes, ${r} rooms, ${SLOTS} slots, ${p} proctors (load <= ${LOAD})`);
console.log(`exams scheduled = max flow = ${scheduled} of ${c}`);
for (let i = 0; i < c; i++) {
  if (flow[s][cls(i)] === 0) { console.log(`  class ${i} (${ENROLL[i]} students): cannot be scheduled`); continue; }
  const path = walk(flow, cls(i), t).slice(1); // follow this class's unit of flow
  const j = path[0] - room(0), k = (path[1] - rs(0, 0)) % SLOTS, q = Math.floor((path[2] - ps(0, 0)) / SLOTS);
  console.log(`  class ${i} (${ENROLL[i]} students): room ${j} (${ROOM_CAP[j]} seats), slot ${k}, proctor ${q}`);
}

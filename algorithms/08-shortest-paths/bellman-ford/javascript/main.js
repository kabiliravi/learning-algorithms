// Bellman-Ford shortest paths with negative edges and negative-cycle detection
// (Erickson, Algorithms, Section 8.7).
// Usage: node main.js   -- runs on two built-in graphs (source 0).
// Each pass relaxes every tense edge (in input order); after i passes dist(v) is at most the
// length of the shortest walk to v with at most i edges. V-1 passes suffice unless a negative
// cycle is reachable, in which case some edge is still tense afterward.

const N = 5;
const GOOD = [[0, 1, 6], [0, 2, 7], [1, 2, 8], [1, 3, 5], [1, 4, -4], [2, 3, -3], [2, 4, 9], [3, 1, -2], [4, 0, 2], [4, 3, 7]];
const BAD = [[0, 1, 6], [0, 2, 7], [1, 2, 8], [1, 3, 5], [1, 4, -4], [2, 3, -3], [2, 4, 9], [3, 1, -2], [4, 0, 2], [4, 3, 1]];
const show = (dist) => "[" + dist.map((d) => (d === null ? "inf" : String(d))).join(", ") + "]";
const tense = (dist, u, v, w) => dist[u] !== null && (dist[v] === null || dist[u] + w < dist[v]);

function bellmanFord(name, edges, s = 0) {
  console.log(`${name}: V=${N}, E=${edges.length}, source ${s}`);
  const dist = new Array(N).fill(null), pred = new Array(N).fill(-1), predW = new Array(N).fill(0);
  dist[s] = 0;
  for (let i = 1; i < N; i++) {
    let changed = false;
    for (const [u, v, w] of edges) if (tense(dist, u, v, w)) { dist[v] = dist[u] + w; pred[v] = u; predW[v] = w; changed = true; }
    console.log(`  pass ${i}: ${show(dist)}`);
    if (!changed) { console.log("  no tense edges left; stopping early"); break; }
  }
  for (const [u, v, w] of edges) { // one more pass: anything still tense?
    if (!tense(dist, u, v, w)) continue;
    pred[v] = u; predW[v] = w;
    let x = v;
    for (let k = 0; k < N; k++) x = pred[x]; // walk back V times to land on the cycle
    const cycle = [x];
    let length = predW[x];
    for (let y = pred[x]; y !== x; y = pred[y]) { cycle.push(y); length += predW[y]; }
    cycle.push(x);
    cycle.reverse();
    console.log(`  edge ${u}->${v} still tense: negative cycle ${cycle.join(" -> ")} (length ${length})`);
    return;
  }
  console.log(`  shortest distances ${show(dist)}, predecessors [${pred.join(", ")}]`);
}

bellmanFord("graph A", GOOD);
bellmanFord("graph B", BAD);

// Dynamic programming on trees: maximum independent set in a rooted tree
// (Erickson, Algorithms, Section 3.10).
// Usage: node main.js P0 P1 ... -- parent of each vertex (-1 for the root; parent[v] < v).

function treeMis(parent) {
  const n = parent.length;
  const children = Array.from({ length: n }, () => []);
  for (let v = 1; v < n; v++) children[parent[v]].push(v);
  const yes = new Array(n).fill(1); // MISyes(v): best set in subtree(v) containing v
  const no = new Array(n).fill(0);  // MISno(v):  best set in subtree(v) excluding v
  for (let v = n - 1; v >= 0; v--) { // children before parents
    for (const w of children[v]) { yes[v] += no[w]; no[v] += Math.max(yes[w], no[w]); }
  }
  const taken = new Array(n).fill(false);
  for (let v = 0; v < n; v++) { // reconstruct top-down
    const parentTaken = v > 0 && taken[parent[v]];
    taken[v] = !parentTaken && yes[v] >= no[v];
  }
  return [Math.max(yes[0], no[0]), [...taken.keys()].filter((v) => taken[v])];
}

console.log("Maximum independent set in a tree");
const args = process.argv.slice(2);
const trees = args.length ? [args.map(Number)] : [
  [-1, 0, 0, 1, 1, 2, 2, 3, 3, 6],
  [-1, 0, 1, 2, 3, 4, 5],
  [-1, 0, 0, 0, 0, 0],
  [-1],
  [-1, 0, 0, 0, 1, 1, 2, 3, 3, 3, 4, 7, 7, 9]];
for (const parent of trees) {
  const [size, chosen] = treeMis(parent);
  console.log(`parents [${parent.join(", ")}]: MIS size ${size}, vertices [${chosen.join(", ")}]`);
}

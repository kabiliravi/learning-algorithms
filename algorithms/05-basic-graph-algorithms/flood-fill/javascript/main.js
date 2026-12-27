// Flood fill as a graph reduction: pixels are vertices, 4-neighbors of the same color are edges
// (Erickson, Algorithms, Section 5.7).
// Usage: node main.js [ROW COL]   -- fill the region containing pixel (ROW, COL) with '*'.

const IMAGE = ["..##......", ".#..#..##.", ".#..#.#..#", "..##..#..#", "......#.#.", ".###...#.."];

// Recolor the 4-connected region of (r, c); returns the number of pixels changed.
function floodFill(img, r, c, color) {
  const old = img[r][c];
  if (old === color) return 0;
  const stack = [[r, c]];
  let changed = 0;
  while (stack.length) { // whatever-first search on the implicit grid graph
    const [i, j] = stack.pop();
    if (i >= 0 && i < img.length && j >= 0 && j < img[0].length && img[i][j] === old) {
      img[i][j] = color;
      changed++;
      stack.push([i - 1, j], [i + 1, j], [i, j - 1], [i, j + 1]);
    }
  }
  return changed;
}

const a = process.argv.slice(2).map(Number);
const seeds = a.length === 2 ? [[a[0], a[1], "*"]] : [[1, 2, "*"], [2, 7, "o"], [0, 0, "~"]];
const img = IMAGE.map((row) => [...row]);
console.log("Flood fill");
console.log("before:");
img.forEach((row) => console.log("  " + row.join("")));
for (const [r, c, color] of seeds) console.log(`fill (${r},${c}) with '${color}': ${floodFill(img, r, c, color)} pixels`);
console.log("after:");
img.forEach((row) => console.log("  " + row.join("")));

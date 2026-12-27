// Huffman codes: optimal prefix-free binary codes (Erickson, Algorithms, Section 4.4).
// Usage: node main.js [TEXT]
// Ties are broken by node id (leaves in sorted symbol order, then merged nodes in creation order).

function huffman(text) {
  const symbols = [...new Set(text)].sort();
  const freq = symbols.map((c) => [...text].filter((x) => x === c).length);
  const nodes = freq.map((f) => [f, -1, -1]); // [frequency, left, right]
  const active = [...nodes.keys()];
  const extractMin = () => {
    let best = 0;
    for (let k = 1; k < active.length; k++) {
      const v = active[k], b = active[best];
      if (nodes[v][0] < nodes[b][0] || (nodes[v][0] === nodes[b][0] && v < b)) best = k;
    }
    return active.splice(best, 1)[0];
  };
  while (active.length > 1) { // merge the two least frequent subtrees
    const x = extractMin(), y = extractMin();
    nodes.push([nodes[x][0] + nodes[y][0], x, y]);
    active.push(nodes.length - 1);
  }
  const codes = new Map();
  const assign = (v, prefix) => {
    if (nodes[v][1] === -1) codes.set(symbols[v], prefix || "0");
    else { assign(nodes[v][1], prefix + "0"); assign(nodes[v][2], prefix + "1"); }
  };
  if (nodes.length) assign(active[0], "");
  return [symbols, freq, codes];
}

function decode(bits, codes) {
  const inverse = new Map([...codes].map(([s, c]) => [c, s]));
  let out = "", cur = "";
  for (const b of bits) {
    cur += b;
    if (inverse.has(cur)) { out += inverse.get(cur); cur = ""; } // prefix-free
  }
  return out;
}

const text = process.argv[2] ?? "she sells sea shells by the sea shore";
const [symbols, freq, codes] = huffman(text);
console.log(`Huffman code for "${text}"`);
symbols.forEach((s, i) => console.log(`  '${s}' freq ${String(freq[i]).padStart(2)} code ${codes.get(s)}`));
const bits = [...text].map((c) => codes.get(c)).join("");
const fixed = Math.max(1, (symbols.length - 1).toString(2).length * (symbols.length > 1 ? 1 : 0)) * text.length;
console.log(`encoded length ${bits.length} bits (fixed-length code: ${fixed} bits)`);
console.log(`first bits ${bits.slice(0, 48)}`);
console.log(`decodes correctly: ${decode(bits, codes) === text ? "yes" : "no"}`);

// Text segmentation by dynamic programming (Erickson, Algorithms, Section 3.3).
// Usage: node main.js [TEXT]   -- splits TEXT into words of the built-in dictionary.

const WORDS = new Set(["a", "and", "art", "at", "bot", "both", "ear", "earth", "hand", "hands", "he", "hear",
  "heart", "pin", "sat", "saturn", "spin", "than", "turn", "urn", "urns"]);

// Fill split[i] (can s[i..] be split?) and count[i] from right to left.
function segment(s) {
  const n = s.length;
  const split = new Array(n + 1).fill(false), count = new Array(n + 1).fill(0n);
  split[n] = true; count[n] = 1n;
  for (let i = n - 1; i >= 0; i--) { // each entry depends only on entries to its right
    for (let j = i + 1; j <= n; j++) {
      if (WORDS.has(s.slice(i, j))) { split[i] = split[i] || split[j]; count[i] += count[j]; }
    }
  }
  if (!split[0]) return [null, 0n];
  const words = [];
  for (let i = 0; i < n;) { // reconstruct: shortest valid first word
    let j = i + 1;
    while (!(WORDS.has(s.slice(i, j)) && split[j])) j++;
    words.push(s.slice(i, j));
    i = j;
  }
  return [words, count[0]];
}

console.log("Text segmentation (dynamic programming)");
const texts = process.argv.length > 2 ? [process.argv[2]]
  : ["bothearthandsaturnspin", "heartsatspin", "earthurnsx", "", "heart".repeat(12)];
for (const s of texts) {
  const [words, count] = segment(s);
  console.log(`"${s}": ${words === null ? "not splittable" : words.join(" ")} (${count} segmentations)`);
}

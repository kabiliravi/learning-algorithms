// Text segmentation (interpunctio verborum) by backtracking (Erickson, Algorithms, Section 2.5).
// Usage: node main.js [TEXT]   -- splits TEXT into words of the built-in dictionary.

const WORDS = new Set(["a", "and", "art", "at", "bot", "both", "ear", "earth", "hand", "hands", "he", "hear",
  "heart", "pin", "sat", "saturn", "spin", "than", "turn", "urn", "urns"]);
let calls = 0;

// Return a list of words that spells s[i..], or null. Tries shorter first words first.
function splittable(s, i) {
  calls++;
  if (i === s.length) return [];
  for (let j = i + 1; j <= s.length; j++) {
    if (WORDS.has(s.slice(i, j))) {
      const rest = splittable(s, j);
      if (rest !== null) return [s.slice(i, j), ...rest];
    }
  }
  return null;
}

// Number of different ways to split s[i..] into words.
function countSplits(s, i) {
  if (i === s.length) return 1;
  let total = 0;
  for (let j = i + 1; j <= s.length; j++) if (WORDS.has(s.slice(i, j))) total += countSplits(s, j);
  return total;
}

console.log("Text segmentation (backtracking)");
const texts = process.argv.length > 2 ? [process.argv[2]] : ["bothearthandsaturnspin", "heartsatspin", "earthurnsx", ""];
for (const s of texts) {
  calls = 0;
  const words = splittable(s, 0);
  const shown = words === null ? "not splittable" : words.join(" ");
  console.log(`"${s}": ${shown} (${calls} calls, ${countSplits(s, 0)} segmentations)`);
}

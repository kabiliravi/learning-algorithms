"""Text segmentation by dynamic programming (Erickson, Algorithms, Section 3.3).

Usage: python main.py [TEXT]   -- splits TEXT into words of the built-in dictionary.
"""
import sys

WORDS = {"a", "and", "art", "at", "bot", "both", "ear", "earth", "hand", "hands", "he", "hear",
         "heart", "pin", "sat", "saturn", "spin", "than", "turn", "urn", "urns"}


def segment(s: str):
    """Fill Splittable[i] (can s[i:] be split?) and Count[i] from right to left."""
    n = len(s)
    split = [False] * (n + 1)
    count = [0] * (n + 1)
    split[n], count[n] = True, 1
    for i in range(n - 1, -1, -1):          # each entry depends only on entries to its right
        for j in range(i + 1, n + 1):
            if s[i:j] in WORDS:
                split[i] = split[i] or split[j]
                count[i] += count[j]
    if not split[0]:
        return None, 0
    words, i = [], 0                         # reconstruct: shortest valid first word
    while i < n:
        j = next(j for j in range(i + 1, n + 1) if s[i:j] in WORDS and split[j])
        words.append(s[i:j])
        i = j
    return words, count[0]


def main() -> None:
    print("Text segmentation (dynamic programming)")
    texts = [sys.argv[1]] if len(sys.argv) > 1 else [
        "bothearthandsaturnspin", "heartsatspin", "earthurnsx", "", "heart" * 12]
    for s in texts:
        words, count = segment(s)
        shown = "not splittable" if words is None else " ".join(words)
        print(f'"{s}": {shown} ({count} segmentations)')


if __name__ == "__main__":
    main()

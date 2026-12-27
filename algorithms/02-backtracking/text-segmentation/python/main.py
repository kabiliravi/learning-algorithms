"""Text segmentation (interpunctio verborum) by backtracking (Erickson, Algorithms, Section 2.5).

Usage: python main.py [TEXT]   -- splits TEXT into words of the built-in dictionary.
"""
import sys

WORDS = {"a", "and", "art", "at", "bot", "both", "ear", "earth", "hand", "hands", "he", "hear",
         "heart", "pin", "sat", "saturn", "spin", "than", "turn", "urn", "urns"}
calls = 0


def splittable(s: str, i: int) -> list[str] | None:
    """Return a list of words that spells s[i:], or None. Tries shorter first words first."""
    global calls
    calls += 1
    if i == len(s):
        return []
    for j in range(i + 1, len(s) + 1):
        if s[i:j] in WORDS:
            rest = splittable(s, j)
            if rest is not None:
                return [s[i:j]] + rest
    return None


def count_splits(s: str, i: int) -> int:
    """Number of different ways to split s[i:] into words."""
    if i == len(s):
        return 1
    return sum(count_splits(s, j) for j in range(i + 1, len(s) + 1) if s[i:j] in WORDS)


def main() -> None:
    global calls
    print("Text segmentation (backtracking)")
    texts = [sys.argv[1]] if len(sys.argv) > 1 else ["bothearthandsaturnspin", "heartsatspin", "earthurnsx", ""]
    for s in texts:
        calls = 0
        words = splittable(s, 0)
        shown = "not splittable" if words is None else " ".join(words)
        print(f'"{s}": {shown} ({calls} calls, {count_splits(s, 0)} segmentations)')


if __name__ == "__main__":
    main()

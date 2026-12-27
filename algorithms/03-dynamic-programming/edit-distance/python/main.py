"""Edit distance (Levenshtein) by dynamic programming (Erickson, Algorithms, Section 3.7).

Usage: python main.py [A B]   -- prints the distance and an optimal alignment.
"""
import sys


def edit_distance(a: str, b: str) -> list[list[int]]:
    """Edit[i][j] = minimum insertions + deletions + substitutions turning a[:i] into b[:j]."""
    m, n = len(a), len(b)
    e = [[0] * (n + 1) for _ in range(m + 1)]
    for i in range(m + 1):
        e[i][0] = i
    for j in range(n + 1):
        e[0][j] = j
    for i in range(1, m + 1):              # row-major order: up, left and diagonal are ready
        for j in range(1, n + 1):
            ins = e[i][j - 1] + 1
            dele = e[i - 1][j] + 1
            rep = e[i - 1][j - 1] + (a[i - 1] != b[j - 1])
            e[i][j] = min(ins, dele, rep)
    return e


def alignment(a: str, b: str, e: list[list[int]]) -> tuple[str, str]:
    """Walk back from (m, n), preferring diagonal, then deletion, then insertion."""
    top, bot = [], []
    i, j = len(a), len(b)
    while i > 0 or j > 0:
        if i > 0 and j > 0 and e[i][j] == e[i - 1][j - 1] + (a[i - 1] != b[j - 1]):
            top.append(a[i - 1]); bot.append(b[j - 1]); i -= 1; j -= 1
        elif i > 0 and e[i][j] == e[i - 1][j] + 1:
            top.append(a[i - 1]); bot.append("-"); i -= 1
        else:
            top.append("-"); bot.append(b[j - 1]); j -= 1
    return "".join(reversed(top)), "".join(reversed(bot))


def print_table(a: str, b: str, e: list[list[int]]) -> None:
    print("      " + "".join(f"{c:>3}" for c in b))
    for i in range(len(a) + 1):
        label = a[i - 1] if i > 0 else ""
        print(f"{label:>3}" + "".join(f"{v:>3}" for v in e[i]))


def main() -> None:
    print("Edit distance")
    pairs = [(sys.argv[1], sys.argv[2])] if len(sys.argv) == 3 else [
        ("FOOD", "MONEY"), ("ALGORITHM", "ALTRUISTIC"), ("KITTEN", "SITTING"), ("", "ABC")]
    for t, (a, b) in enumerate(pairs):
        e = edit_distance(a, b)
        top, bot = alignment(a, b, e)
        print(f"{a} -> {b}: distance {e[len(a)][len(b)]}")
        print(f"  {top}\n  {bot}")
        if t == 0:
            print_table(a, b, e)


if __name__ == "__main__":
    main()

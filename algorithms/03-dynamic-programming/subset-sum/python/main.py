"""Subset Sum by dynamic programming, O(nT) time (Erickson, Algorithms, Section 3.8).

Usage: python main.py T X1 X2 ...
"""
import sys


def subset_sum(x: list[int], t: int) -> list[int] | None:
    """SS[i][s] is True iff some subset of x[i:] sums to s. Returns one subset or None."""
    n = len(x)
    ss = [[False] * (t + 1) for _ in range(n + 1)]
    ss[n][0] = True                                  # only the empty sum is reachable from nothing
    for i in range(n - 1, -1, -1):                   # row i depends only on row i+1
        for s in range(t + 1):
            ss[i][s] = ss[i + 1][s] or (s >= x[i] and ss[i + 1][s - x[i]])
    if not ss[0][t]:
        return None
    subset, s = [], t
    for i in range(n):                               # reconstruct, preferring to include x[i]
        if s >= x[i] and ss[i + 1][s - x[i]]:
            subset.append(x[i])
            s -= x[i]
    return subset


def main() -> None:
    print("Subset sum (dynamic programming)")
    if len(sys.argv) > 2:
        cases = [([int(v) for v in sys.argv[2:]], int(sys.argv[1]))]
    else:
        x = [8, 6, 7, 5, 3, 10, 9]
        cases = [(x, 15), (x, 5), (x, 4), (x, 48), (x, 49), ([], 0)]
    for x, t in cases:
        s = subset_sum(x, t)
        print(f"X={x} T={t}: {'no subset' if s is None else s}")
    if len(sys.argv) <= 2:
        big = [(i * 37) % 101 + 1 for i in range(40)]
        for t in [1000, 2023]:
            s = subset_sum(big, t)
            print(f"n=40 T={t}: {'no subset' if s is None else f'{len(s)} elements, sum {sum(s)}'} ({41 * (t + 1)} table cells)")


if __name__ == "__main__":
    main()

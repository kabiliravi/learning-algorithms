"""Longest increasing subsequence by dynamic programming, both recurrences
(Erickson, Algorithms, Section 3.6).

Usage: python main.py [N1 N2 ...]
"""
import sys

NEG_INF = float("-inf")


def lis_bigger_table(a: list[int]) -> int:
    """First recurrence ('is this next?'): LISbigger[i][j] over all O(n^2) pairs i < j."""
    b = [NEG_INF] + a                       # b[0] is the -infinity sentinel
    n = len(a)
    t = [[0] * (n + 2) for _ in range(n + 1)]  # t[i][n+1] = 0
    for j in range(n, 0, -1):               # fill columns right to left
        for i in range(j):
            skip = t[i][j + 1]
            t[i][j] = max(skip, 1 + t[j][j + 1]) if b[i] < b[j] else skip
    return t[0][1]


def lis_first_table(a: list[int]) -> tuple[int, list[int]]:
    """Second recurrence ('what's next?'): LISfirst[i]; also reconstructs one LIS."""
    b = [NEG_INF] + a
    n = len(a)
    first = [0] * (n + 1)
    for i in range(n, -1, -1):              # fill right to left
        first[i] = 1 + max([first[j] for j in range(i + 1, n + 1) if b[j] > b[i]], default=0)
    seq, i = [], 0
    while first[i] > 1:                     # follow any successor that keeps the length optimal
        i = next(j for j in range(i + 1, n + 1) if b[j] > b[i] and first[j] == first[i] - 1)
        seq.append(b[i])
    return first[0] - 1, seq


def main() -> None:
    print("Longest increasing subsequence (dynamic programming)")
    samples = [[int(x) for x in sys.argv[1:]]] if len(sys.argv) > 1 else [
        [3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5, 8, 9, 7], [5, 4, 3, 2, 1], [1, 2, 3, 4, 5, 6, 7, 8], [7], []]
    for a in samples:
        x = lis_bigger_table(a)
        y, seq = lis_first_table(a)
        print(f"{a}: LIS length {x} = {y}, one LIS: {seq}")
    if len(sys.argv) == 1:
        a = [(i * 7919 + 13) % 10007 for i in range(1000)]
        y, seq = lis_first_table(a)
        print(f"n=1000 pseudo-random: LIS length {lis_bigger_table(a)} = {y}, starts {seq[:5]}")


if __name__ == "__main__":
    main()

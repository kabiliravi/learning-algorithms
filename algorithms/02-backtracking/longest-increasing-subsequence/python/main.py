"""Longest increasing subsequence by backtracking, two formulations
(Erickson, Algorithms, Sections 2.6 and 2.7).

Usage: python main.py [N1 N2 ...]   -- length of the LIS of the given integers.
"""
import sys

calls = 0


def lis_bigger(a: list[int], i: int, j: int) -> int:
    """'Is this next?': LIS of a[j:] whose elements all exceed a[i] (i = -1 means -infinity)."""
    global calls
    calls += 1
    if j == len(a):
        return 0
    skip = lis_bigger(a, i, j + 1)
    if i == -1 or a[j] > a[i]:
        return max(skip, 1 + lis_bigger(a, j, j + 1))
    return skip


def lis_first(a: list[int], i: int) -> int:
    """'What's next?': length of the longest increasing subsequence that starts with a[i]."""
    global calls
    calls += 1
    best = 0
    for j in range(i + 1, len(a)):
        if i == -1 or a[j] > a[i]:
            best = max(best, lis_first(a, j))
    return 1 + best


def main() -> None:
    global calls
    print("Longest increasing subsequence (backtracking)")
    samples = [[int(x) for x in sys.argv[1:]]] if len(sys.argv) > 1 else [
        [3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5, 8, 9, 7], [5, 4, 3, 2, 1], [1, 2, 3, 4, 5, 6, 7, 8], [7], []]
    for a in samples:
        calls = 0
        x = lis_bigger(a, -1, 0); c1 = calls
        calls = 0
        y = lis_first(a, -1) - 1; c2 = calls   # the -infinity sentinel is not part of the answer
        print(f"{a}: LIS length {x} (is-this-next {c1} calls) = {y} (what's-next {c2} calls)")


if __name__ == "__main__":
    main()

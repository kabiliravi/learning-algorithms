"""Subset Sum by backtracking (Erickson, Algorithms, Section 2.3).

Usage: python main.py T X1 X2 ...   -- is there a subset of the X's that sums to T?
"""
import sys

calls = 0


def subset_sum(x: list[int], i: int, t: int) -> list[int] | None:
    """Return a subset of x[i:] summing to t, or None. Elements are positive."""
    global calls
    calls += 1
    if t == 0:
        return []
    if t < 0 or i == len(x):
        return None
    with_x = subset_sum(x, i + 1, t - x[i])   # include x[i] ...
    if with_x is not None:
        return [x[i]] + with_x
    return subset_sum(x, i + 1, t)            # ... or exclude it


def main() -> None:
    global calls
    print("Subset sum (backtracking)")
    if len(sys.argv) > 2:
        cases = [([int(v) for v in sys.argv[2:]], int(sys.argv[1]))]
    else:
        x = [8, 6, 7, 5, 3, 10, 9]
        cases = [(x, 15), (x, 5), (x, 4), (x, 48), (x, 49), ([], 0)]
    for x, t in cases:
        calls = 0
        s = subset_sum(x, 0, t)
        result = "no subset" if s is None else f"{s}"
        print(f"X={x} T={t}: {result} ({calls} calls)")


if __name__ == "__main__":
    main()

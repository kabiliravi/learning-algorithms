"""Optimal binary search trees by backtracking (Erickson, Algorithms, Section 2.8).

Usage: python main.py [F1 F2 ...]   -- access frequencies of keys 1..n in sorted order.
"""
import sys

calls = 0


def opt_cost(f: list[int], i: int, k: int) -> int:
    """Minimum total cost sum f[x] * depth(x) of a BST on keys i..k (0-based, inclusive)."""
    global calls
    calls += 1
    if i > k:
        return 0
    total = sum(f[i:k + 1])  # every key in the subtree is one level deeper than its root
    return total + min(opt_cost(f, i, r - 1) + opt_cost(f, r + 1, k) for r in range(i, k + 1))


def main() -> None:
    global calls
    print("Optimal binary search tree (backtracking)")
    samples = [[int(x) for x in sys.argv[1:]]] if len(sys.argv) > 1 else [
        [5, 2, 8, 1, 4, 9, 3], [1, 1, 1, 1, 1, 1, 1], [3, 1, 4, 1, 5, 9, 2, 6, 5, 3], [10]]
    for f in samples:
        calls = 0
        c = opt_cost(f, 0, len(f) - 1)
        print(f"frequencies {f}: optimal cost {c} ({calls} calls)")


if __name__ == "__main__":
    main()

"""Optimal binary search trees by dynamic programming, O(n^3) (Erickson, Algorithms, Section 3.9).

Usage: python main.py [F1 F2 ...]   -- access frequencies of keys 1..n in sorted order.
"""
import sys


def optimal_bst(f: list[int]):
    """OptCost[i][k] for keys i..k (1-based); Root[i][k] is the smallest optimal root."""
    n = len(f)
    pre = [0] * (n + 1)
    for i in range(n):
        pre[i + 1] = pre[i] + f[i]           # F(i, k) = pre[k] - pre[i-1]
    cost = [[0] * (n + 2) for _ in range(n + 2)]
    root = [[0] * (n + 2) for _ in range(n + 2)]
    for d in range(n):                        # by increasing interval length k - i = d
        for i in range(1, n - d + 1):
            k = i + d
            best, best_r = None, 0
            for r in range(i, k + 1):
                c = cost[i][r - 1] + cost[r + 1][k]
                if best is None or c < best:
                    best, best_r = c, r
            cost[i][k] = pre[k] - pre[i - 1] + best
            root[i][k] = best_r
    return cost, root


def render(root, i: int, k: int) -> str:
    if i > k:
        return "-"
    r = root[i][k]
    return str(r) if i == k else f"{r}({render(root, i, r - 1)}, {render(root, r + 1, k)})"


def main() -> None:
    print("Optimal binary search tree (dynamic programming); keys are 1..n")
    samples = [[int(x) for x in sys.argv[1:]]] if len(sys.argv) > 1 else [
        [5, 2, 8, 1, 4, 9, 3], [1, 1, 1, 1, 1, 1, 1], [3, 1, 4, 1, 5, 9, 2, 6, 5, 3], [10]]
    for f in samples:
        cost, root = optimal_bst(f)
        n = len(f)
        print(f"frequencies {f}: optimal cost {cost[1][n]}, tree {render(root, 1, n)}")
    if len(sys.argv) == 1:
        f = [(i * 13) % 17 + 1 for i in range(60)]
        cost, root = optimal_bst(f)
        print(f"n=60: optimal cost {cost[1][60]}, root {root[1][60]}")


if __name__ == "__main__":
    main()

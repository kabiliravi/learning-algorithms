"""Dynamic programming on trees: maximum independent set in a rooted tree
(Erickson, Algorithms, Section 3.10).

Usage: python main.py P0 P1 ... -- parent of each vertex (-1 for the root; parent[v] < v).
"""
import sys


def tree_mis(parent: list[int]) -> tuple[int, list[int]]:
    n = len(parent)
    children = [[] for _ in range(n)]
    for v in range(1, n):
        children[parent[v]].append(v)
    yes = [1] * n   # MISyes(v): largest independent set in subtree(v) that contains v
    no = [0] * n    # MISno(v):  largest independent set in subtree(v) that excludes v
    for v in range(n - 1, -1, -1):               # children before parents (postorder suffices)
        for w in children[v]:
            yes[v] += no[w]
            no[v] += max(yes[w], no[w])
    taken = [False] * n
    for v in range(n):                           # reconstruct top-down
        parent_taken = v > 0 and taken[parent[v]]
        taken[v] = not parent_taken and yes[v] >= no[v]
    return max(yes[0], no[0]), [v for v in range(n) if taken[v]]


def main() -> None:
    print("Maximum independent set in a tree")
    trees = [[int(x) for x in sys.argv[1:]]] if len(sys.argv) > 1 else [
        [-1, 0, 0, 1, 1, 2, 2, 3, 3, 6],
        [-1, 0, 1, 2, 3, 4, 5],
        [-1, 0, 0, 0, 0, 0],
        [-1],
        [-1, 0, 0, 0, 1, 1, 2, 3, 3, 3, 4, 7, 7, 9]]
    for parent in trees:
        size, chosen = tree_mis(parent)
        print(f"parents {parent}: MIS size {size}, vertices {chosen}")


if __name__ == "__main__":
    main()

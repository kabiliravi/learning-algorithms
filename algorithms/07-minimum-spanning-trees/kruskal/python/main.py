"""Kruskal's minimum spanning tree algorithm with union-find
(Erickson, Algorithms, Section 7.5).

Usage: python main.py   -- runs on a built-in weighted undirected graph.
Ties between equal weights are broken by edge index, which makes all weights distinct.
"""

N = 7
EDGES = [(0, 1, 4), (0, 2, 1), (1, 2, 2), (1, 3, 5), (2, 3, 8), (2, 4, 10), (3, 4, 2), (3, 5, 6), (4, 5, 3), (5, 6, 1)]


def find(parent: list[int], x: int) -> int:
    while parent[x] != x:
        parent[x] = parent[parent[x]]   # path halving
        x = parent[x]
    return x


def main() -> None:
    parent = list(range(N))
    rank = [0] * N
    order = sorted(range(len(EDGES)), key=lambda i: (EDGES[i][2], i))
    print(f"Kruskal on V={N}, E={len(EDGES)}; edges in sorted order:")
    total, tree = 0, []
    for i in order:
        u, v, w = EDGES[i]
        ru, rv = find(parent, u), find(parent, v)
        if ru == rv:
            print(f"  ({u},{v}) w={w:>2}: useless (both ends in one component)")
            continue
        if rank[ru] < rank[rv]:          # union by rank
            ru, rv = rv, ru
        parent[rv] = ru
        if rank[ru] == rank[rv]:
            rank[ru] += 1
        tree.append(i)
        total += w
        print(f"  ({u},{v}) w={w:>2}: safe -> add")
    print(f"MST has {len(tree)} edges, total weight {total}")


if __name__ == "__main__":
    main()

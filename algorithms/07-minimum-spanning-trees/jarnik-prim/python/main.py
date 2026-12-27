"""Jarnik's (Prim's) minimum spanning tree algorithm (Erickson, Algorithms, Section 7.4).

Usage: python main.py [S]   -- start vertex S (default 0).
Grows one tree from S, always adding the lightest edge with exactly one endpoint in the tree.
The priority queue is a linear scan over vertices; ties are broken by edge index.
"""
import sys

N = 7
EDGES = [(0, 1, 4), (0, 2, 1), (1, 2, 2), (1, 3, 5), (2, 3, 8), (2, 4, 10), (3, 4, 2), (3, 5, 6), (4, 5, 3), (5, 6, 1)]


def main() -> None:
    s = int(sys.argv[1]) if len(sys.argv) > 1 else 0
    adj = [[] for _ in range(N)]
    for i, (u, v, w) in enumerate(EDGES):
        adj[u].append((v, i))
        adj[v].append((u, i))
    in_tree = [False] * N
    best = [None] * N            # best[v] = index of the lightest edge from the tree to v
    key = lambda i: (EDGES[i][2], i)
    in_tree[s] = True
    for w, i in adj[s]:
        best[w] = i
    print(f"Jarnik/Prim from vertex {s}")
    total = 0
    for _ in range(N - 1):
        v = -1
        for x in range(N):       # extract-min over fringe vertices
            if not in_tree[x] and best[x] is not None and (v == -1 or key(best[x]) < key(best[v])):
                v = x
        if v == -1:
            break                # graph is disconnected
        a, b, w = EDGES[best[v]]
        in_tree[v] = True
        total += w
        print(f"  add ({a},{b}) w={w} -> vertex {v} joins the tree")
        for x, i in adj[v]:      # decrease-key
            if not in_tree[x] and (best[x] is None or key(i) < key(best[x])):
                best[x] = i
    print(f"MST total weight {total}")


if __name__ == "__main__":
    main()

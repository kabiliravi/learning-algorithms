"""Whatever-first search with three kinds of bag: stack (depth-first-ish), queue
(breadth-first) and priority queue (best-first) (Erickson, Algorithms, Sections 5.5-5.6).

Usage: python main.py [S]   -- start vertex (default 0).
"""
import sys

N = 7
EDGES = [(0, 1, 4), (0, 2, 1), (1, 2, 2), (1, 3, 5), (2, 3, 8), (2, 4, 10), (3, 4, 2), (3, 5, 6), (4, 5, 3), (5, 6, 1)]


def build():
    adj = [[] for _ in range(N)]
    for u, v, w in EDGES:
        adj[u].append((v, w)); adj[v].append((u, w))
    for lst in adj:
        lst.sort()
    return adj


def whatever_first_search(adj, s: int, kind: str):
    """Put (parent, vertex, edge weight) triples into the bag; mark a vertex when it is taken out."""
    bag = [(-1, s, 0)]
    marked = [False] * N
    parent = [-1] * N
    depth = [0] * N
    order, inserts, tree_weight = [], 1, 0
    while bag:
        if kind == "stack":
            p, v, w = bag.pop()                       # last in, first out
        elif kind == "queue":
            p, v, w = bag.pop(0)                      # first in, first out
        else:
            k = min(range(len(bag)), key=lambda i: (bag[i][2], bag[i][1], bag[i][0]))
            p, v, w = bag.pop(k)                      # smallest edge weight first
        if not marked[v]:
            marked[v] = True
            parent[v] = p
            depth[v] = depth[p] + 1 if p >= 0 else 0
            tree_weight += w
            order.append(v)
            for u, wt in adj[v]:
                bag.append((v, u, wt))
                inserts += 1
    return order, parent, depth, inserts, tree_weight


def main() -> None:
    s = int(sys.argv[1]) if len(sys.argv) > 1 else 0
    adj = build()
    print(f"Whatever-first search from {s} (V={N}, E={len(EDGES)})")
    for kind in ["stack", "queue", "priority"]:
        order, parent, depth, inserts, tw = whatever_first_search(adj, s, kind)
        print(f"{kind:>8} bag: visit order {order}")
        print(f"          parents {parent}, {inserts} bag insertions")
        if kind == "queue":
            print(f"          depths (fewest edges from {s}) {depth}")
        if kind == "priority":
            print(f"          tree weight {tw} (best-first by edge weight is Jarnik/Prim)")


if __name__ == "__main__":
    main()

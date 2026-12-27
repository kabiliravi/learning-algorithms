"""Boruvka's minimum spanning tree algorithm (Erickson, Algorithms, Section 7.3).

Usage: python main.py   -- runs on a built-in weighted undirected graph.
Each round, every component adds its lightest outgoing (safe) edge; the number of
components at least halves, so there are at most ceil(log2 V) rounds.
Ties are broken by edge index.
"""

N = 7
EDGES = [(0, 1, 4), (0, 2, 1), (1, 2, 2), (1, 3, 5), (2, 3, 8), (2, 4, 10), (3, 4, 2), (3, 5, 6), (4, 5, 3), (5, 6, 1)]


def label_components(tree_adj: list[list[int]]) -> tuple[list[int], int]:
    """COUNTANDLABEL: whatever-first search over the forest F built so far."""
    comp = [-1] * N
    count = 0
    for s in range(N):
        if comp[s] == -1:
            stack = [s]
            comp[s] = count
            while stack:
                v = stack.pop()
                for w in tree_adj[v]:
                    if comp[w] == -1:
                        comp[w] = count
                        stack.append(w)
            count += 1
    return comp, count


def main() -> None:
    key = lambda i: (EDGES[i][2], i)
    tree_adj = [[] for _ in range(N)]
    in_f = [False] * len(EDGES)
    total, rounds = 0, 0
    print(f"Boruvka on V={N}, E={len(EDGES)}")
    while True:
        comp, count = label_components(tree_adj)
        if count == 1:
            break
        rounds += 1
        safe = [None] * count            # lightest edge leaving each component
        for i, (u, v, w) in enumerate(EDGES):
            cu, cv = comp[u], comp[v]
            if cu != cv:
                if safe[cu] is None or key(i) < key(safe[cu]):
                    safe[cu] = i
                if safe[cv] is None or key(i) < key(safe[cv]):
                    safe[cv] = i
        added = []
        for c in range(count):
            i = safe[c]
            if i is not None and not in_f[i]:
                in_f[i] = True
                u, v, w = EDGES[i]
                tree_adj[u].append(v)
                tree_adj[v].append(u)
                total += w
                added.append(f"({u},{v}) w={w}")
        print(f"  round {rounds}: {count} components {comp}")
        print(f"    safe edges added: {', '.join(added)}")
    print(f"MST total weight {total} after {rounds} rounds")


if __name__ == "__main__":
    main()

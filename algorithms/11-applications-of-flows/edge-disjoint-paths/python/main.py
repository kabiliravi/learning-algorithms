"""Edge-disjoint paths via maximum flow with unit capacities (Erickson, Algorithms, Section 11.1).

Usage: python main.py   -- finds the maximum number of edge-disjoint s->t paths in a built-in graph.
By Menger's theorem this also equals the minimum number of edges whose removal separates s from t.
"""

N, S, T = 7, 0, 6
EDGES = [(0, 1), (0, 2), (0, 3), (1, 2), (1, 4), (2, 4), (2, 5), (3, 5), (4, 6), (5, 6), (3, 6), (4, 5)]


def max_flow(cap: list[list[int]], s: int, t: int) -> int:
    """Edmonds-Karp on a capacity matrix; cap is turned into the residual matrix in place."""
    n, total = len(cap), 0
    while True:
        parent = [-1] * n
        parent[s] = s
        queue = [s]
        for u in queue:
            for v in range(n):
                if cap[u][v] > 0 and parent[v] == -1:
                    parent[v] = u
                    queue.append(v)
        if parent[t] == -1:
            return total
        b, v = None, t
        while v != s:
            b = cap[parent[v]][v] if b is None else min(b, cap[parent[v]][v])
            v = parent[v]
        v = t
        while v != s:
            cap[parent[v]][v] -= b
            cap[v][parent[v]] += b
            v = parent[v]
        total += b


def main() -> None:
    cap = [[0] * N for _ in range(N)]
    for u, v in EDGES:
        cap[u][v] = 1
    k = max_flow(cap, S, T)
    flow = [[0] * N for _ in range(N)]
    for u, v in EDGES:                        # (no antiparallel edges in this graph)
        flow[u][v] = 1 if cap[u][v] == 0 else 0  # residual 0 means the edge carries flow
    print(f"Edge-disjoint paths from {S} to {T} (V={N}, E={len(EDGES)})")
    print(f"maximum number of edge-disjoint paths = max flow = {k}")
    for _ in range(k):
        path, u = [S], S
        while u != T:
            v = next(w for w in range(N) if flow[u][w] == 1)
            flow[u][v] = 0
            path.append(v)
            u = v
        print(f"  {' -> '.join(map(str, path))}")


if __name__ == "__main__":
    main()

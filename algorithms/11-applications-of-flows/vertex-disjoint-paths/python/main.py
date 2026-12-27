"""Vertex-disjoint paths by splitting every vertex into v_in -> v_out with capacity 1
(Erickson, Algorithms, Section 11.2).

Usage: python main.py   -- compares edge-disjoint and vertex-disjoint s->t paths in a built-in graph.
"""

N, S, T = 8, 0, 7
EDGES = [(0, 1), (0, 2), (0, 3), (1, 4), (2, 4), (3, 5), (4, 5), (4, 6), (5, 7), (6, 7), (4, 7)]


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
    edge_k = max_flow(cap, S, T)
    # Split: v_in = v, v_out = v + N. Edge u->v becomes u_out -> v_in; s and t are not limited.
    big = len(EDGES) + 1
    cap = [[0] * (2 * N) for _ in range(2 * N)]
    for v in range(N):
        cap[v][v + N] = big if v in (S, T) else 1
    for u, v in EDGES:
        cap[u + N][v] = 1
    vert_k = max_flow(cap, S, T + N)
    print(f"Disjoint paths from {S} to {T} (V={N}, E={len(EDGES)})")
    print(f"edge-disjoint paths:   {edge_k}")
    print(f"vertex-disjoint paths: {vert_k} (split graph has {2 * N} vertices)")
    flow = [[0] * N for _ in range(N)]
    for u, v in EDGES:                        # edge u_out -> v_in is used iff its residual is 0
        flow[u][v] = 1 if cap[u + N][v] == 0 else 0
    for _ in range(vert_k):
        path, u = [S], S
        while u != T:
            v = next(w for w in range(N) if flow[u][w] == 1)
            flow[u][v] = 0
            path.append(v)
            u = v
        print(f"  {' -> '.join(map(str, path))}")


if __name__ == "__main__":
    main()

"""Minimum disjoint path cover of a DAG via bipartite matching (Erickson, Algorithms, Section 11.5).

Usage: python main.py   -- covers a built-in DAG of courses with as few chains as possible.
Split every vertex into v_out (left) and v_in (right); edge u->v becomes u_out -> v_in.
Each matched edge glues two vertices onto the same path, so  #paths = V - |max matching|.
"""

N = 8
EDGES = [(0, 1), (0, 2), (1, 3), (2, 3), (3, 4), (2, 5), (5, 6), (4, 7), (6, 7), (1, 5)]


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
    n = 2 * N + 2
    s, t = 2 * N, 2 * N + 1                   # v_out = v, v_in = N + v
    cap = [[0] * n for _ in range(n)]
    for v in range(N):
        cap[s][v] = 1
        cap[N + v][t] = 1
    for u, v in EDGES:
        cap[u][N + v] = 1
    m = max_flow(cap, s, t)
    succ = [-1] * N
    has_pred = [False] * N
    for u, v in EDGES:
        if cap[u][N + v] == 0:                # matched edge: v follows u on a path
            succ[u] = v
            has_pred[v] = True
    print(f"Disjoint path cover of a DAG with V={N}, E={len(EDGES)}")
    print(f"maximum matching = {m}, so minimum number of paths = V - {m} = {N - m}")
    for v in range(N):
        if not has_pred[v]:                   # every path starts at a vertex with no matched predecessor
            path = [v]
            while succ[path[-1]] != -1:
                path.append(succ[path[-1]])
            print(f"  {' -> '.join(map(str, path))}")


if __name__ == "__main__":
    main()

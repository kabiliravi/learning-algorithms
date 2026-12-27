"""Ford-Fulkerson maximum flow with depth-first augmenting paths, plus the minimum cut
read off the final residual graph (Erickson, Algorithms, Sections 10.1-10.4).

Usage: python main.py   -- runs on a built-in flow network, s = 0, t = 5.
"""

N, S, T = 6, 0, 5
EDGES = [(0, 1, 16), (0, 2, 13), (1, 2, 10), (2, 1, 4), (1, 3, 12), (3, 2, 9), (2, 4, 14), (4, 3, 7), (3, 5, 20), (4, 5, 4)]


def dfs_path(res: list[list[int]]) -> list[int] | None:
    """Any s->t path in the residual graph (neighbors tried in increasing order)."""
    parent = [-1] * N
    seen = [False] * N

    def go(u: int) -> bool:
        seen[u] = True
        if u == T:
            return True
        for v in range(N):
            if res[u][v] > 0 and not seen[v]:
                parent[v] = u
                if go(v):
                    return True
        return False

    if not go(S):
        return None
    path = [T]
    while path[-1] != S:
        path.append(parent[path[-1]])
    return path[::-1]


def main() -> None:
    res = [[0] * N for _ in range(N)]       # residual capacities c_f(u->v)
    for u, v, c in EDGES:
        res[u][v] += c
    print(f"Ford-Fulkerson on V={N}, E={len(EDGES)}, s={S}, t={T}")
    total = 0
    while (path := dfs_path(res)) is not None:
        b = min(res[path[i]][path[i + 1]] for i in range(len(path) - 1))   # bottleneck
        for i in range(len(path) - 1):
            u, v = path[i], path[i + 1]
            res[u][v] -= b                  # push b units forward
            res[v][u] += b                  # and allow pushing them back
        total += b
        print(f"  augment {' -> '.join(map(str, path))} by {b} (flow now {total})")
    print(f"maximum flow value |f*| = {total}")
    # Minimum cut: S = vertices reachable from s in the final residual graph.
    reach = [False] * N
    stack = [S]
    reach[S] = True
    while stack:
        u = stack.pop()
        for v in range(N):
            if res[u][v] > 0 and not reach[v]:
                reach[v] = True
                stack.append(v)
    side_s = [v for v in range(N) if reach[v]]
    side_t = [v for v in range(N) if not reach[v]]
    cut = [(u, v, c) for u, v, c in EDGES if reach[u] and not reach[v]]
    print(f"minimum cut: S = {side_s}, T = {side_t}")
    print("  cut edges: " + ", ".join(f"{u}->{v} (cap {c})" for u, v, c in cut))
    print(f"  cut capacity ||S,T|| = {sum(c for _, _, c in cut)}")


if __name__ == "__main__":
    main()

"""Dynamic programming in DAGs: longest path to a target and number of paths,
evaluated in DFS postorder (Erickson, Algorithms, Section 6.4).

Usage: python main.py [S T]   -- source and target vertices (default 0 and 4).
"""
import sys

N = 9
EDGES = [(0, 1, 3), (0, 2, 2), (1, 3, 4), (2, 3, 1), (3, 4, 2), (2, 5, 7), (5, 4, 1), (6, 5, 2), (6, 7, 3), (7, 4, 5), (4, 8, 1)]
NEG_INF = None  # "no path to t"


def solve(t: int):
    adj = [[] for _ in range(N)]
    for u, v, w in EDGES:
        adj[u].append((v, w))
    llp = [NEG_INF] * N      # LLP(v): length of the longest path v ~> t
    nxt = [-1] * N           # successor of v on that path
    paths = [0] * N          # number of distinct paths v ~> t
    done = [False] * N

    def dfs(v: int) -> None:  # memoized recursion = DP in postorder
        done[v] = True
        if v == t:
            llp[v], paths[v] = 0, 1
            return
        for w, wt in adj[v]:
            if not done[w]:
                dfs(w)
            paths[v] += paths[w]
            if llp[w] is not NEG_INF and (llp[v] is NEG_INF or wt + llp[w] > llp[v]):
                llp[v], nxt[v] = wt + llp[w], w

    for v in range(N):
        if not done[v]:
            dfs(v)
    return llp, nxt, paths


def main() -> None:
    s, t = (int(sys.argv[1]), int(sys.argv[2])) if len(sys.argv) == 3 else (0, 4)
    llp, nxt, paths = solve(t)
    print(f"Longest paths to t={t} in a weighted DAG with V={N}, E={len(EDGES)}")
    for v in range(N):
        shown = "-inf" if llp[v] is NEG_INF else str(llp[v])
        print(f"  LLP({v}) = {shown:>4}, paths to t = {paths[v]}")
    if llp[s] is NEG_INF:
        print(f"no path from {s} to {t}")
        return
    path, v = [s], s
    while v != t:
        v = nxt[v]
        path.append(v)
    print(f"longest path {s} ~> {t}: {' -> '.join(map(str, path))} (length {llp[s]})")


if __name__ == "__main__":
    main()

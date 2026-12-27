"""Floyd-Warshall all-pairs shortest paths (Erickson, Algorithms, Section 9.8).

Usage: python main.py   -- runs on a built-in directed graph with negative edges.
dist[u][v] after round r = shortest path from u to v whose intermediate vertices are all < r.
"""

N = 5
EDGES = [(0, 1, 6), (0, 2, 7), (1, 2, 8), (1, 3, 5), (1, 4, -4), (2, 3, -3), (2, 4, 9), (3, 1, -2), (4, 0, 2), (4, 3, 7)]
INF = None


def show(d) -> None:
    print("       " + "".join(f"{v:>5}" for v in range(N)))
    for u in range(N):
        print(f"  {u:>3}: " + "".join(f"{'inf' if x is INF else x:>5}" for x in d[u]))


def main() -> None:
    dist = [[0 if u == v else INF for v in range(N)] for u in range(N)]
    nxt = [[v if u == v else -1 for v in range(N)] for u in range(N)]   # first hop on a shortest u->v path
    for u, v, w in EDGES:
        dist[u][v] = w
        nxt[u][v] = v
    for r in range(N):                       # allow r as an intermediate vertex
        for u in range(N):
            if dist[u][r] is INF:
                continue
            for v in range(N):
                if dist[r][v] is not INF and (dist[u][v] is INF or dist[u][r] + dist[r][v] < dist[u][v]):
                    dist[u][v] = dist[u][r] + dist[r][v]
                    nxt[u][v] = nxt[u][r]
    print(f"Floyd-Warshall on V={N}, E={len(EDGES)}")
    if any(dist[v][v] < 0 for v in range(N)):
        print("negative cycle detected (dist[v][v] < 0)")
        return
    show(dist)
    for s, t in [(2, 0), (3, 4)]:
        path = [s]
        while path[-1] != t:
            path.append(nxt[path[-1]][t])
        print(f"path {s} ~> {t}: {' -> '.join(map(str, path))} (length {dist[s][t]})")


if __name__ == "__main__":
    main()

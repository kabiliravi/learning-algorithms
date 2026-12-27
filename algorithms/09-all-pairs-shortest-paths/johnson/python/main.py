"""Johnson's all-pairs shortest paths: reweight with Bellman-Ford potentials, then run
Dijkstra from every vertex (Erickson, Algorithms, Section 9.3).

Usage: python main.py   -- runs on a built-in directed graph with negative edges.
"""

N = 5
EDGES = [(0, 1, 6), (0, 2, 7), (1, 2, 8), (1, 3, 5), (1, 4, -4), (2, 3, -3), (2, 4, 9), (3, 1, -2), (4, 0, 2), (4, 3, 7)]
INF = None


def show(d) -> None:
    print("       " + "".join(f"{v:>5}" for v in range(N)))
    for u in range(N):
        print(f"  {u:>3}: " + "".join(f"{'inf' if x is INF else x:>5}" for x in d[u]))


def potentials() -> list[int] | None:
    """Bellman-Ford from a new vertex q with a 0-weight edge to every vertex: h(v) = dist(q, v)."""
    h = [0] * N                                # after relaxing q->v for every v
    for _ in range(N):                         # V' - 1 = N rounds suffice
        for u, v, w in EDGES:
            if h[u] + w < h[v]:
                h[v] = h[u] + w
    if any(h[u] + w < h[v] for u, v, w in EDGES):
        return None                            # negative cycle
    return h


def dijkstra(s: int, adj) -> list:
    dist = [INF] * N
    done = [False] * N
    dist[s] = 0
    for _ in range(N):
        u = -1
        for x in range(N):
            if not done[x] and dist[x] is not INF and (u == -1 or dist[x] < dist[u]):
                u = x
        if u == -1:
            break
        done[u] = True
        for v, w in adj[u]:
            if dist[v] is INF or dist[u] + w < dist[v]:
                dist[v] = dist[u] + w
    return dist


def main() -> None:
    print(f"Johnson on V={N}, E={len(EDGES)}")
    h = potentials()
    if h is None:
        print("negative cycle detected")
        return
    print(f"potentials h = {h}")
    adj = [[] for _ in range(N)]
    reweighted = []
    for u, v, w in EDGES:
        w2 = w + h[u] - h[v]                   # w'(u->v) = h(u) + w(u->v) - h(v) >= 0
        adj[u].append((v, w2))
        reweighted.append(f"{u}->{v}:{w}=>{w2}")
    print("reweighted edges: " + ", ".join(reweighted))
    dist = []
    for s in range(N):
        d = dijkstra(s, adj)
        dist.append([INF if d[v] is INF else d[v] - h[s] + h[v] for v in range(N)])   # undo the reweighting
    print("distances:")
    show(dist)


if __name__ == "__main__":
    main()

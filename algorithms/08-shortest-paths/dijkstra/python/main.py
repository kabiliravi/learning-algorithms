"""Dijkstra's single-source shortest-path algorithm (Erickson, Algorithms, Section 8.6).

Usage: python main.py [S]   -- source vertex S (default 0).
The graph is the shared undirected sample (each edge usable in both directions, all
weights non-negative). The priority queue is a linear scan; ties go to the smaller vertex.
"""
import sys

N = 7
EDGES = [(0, 1, 4), (0, 2, 1), (1, 2, 2), (1, 3, 5), (2, 3, 8), (2, 4, 10), (3, 4, 2), (3, 5, 6), (4, 5, 3), (5, 6, 1)]
INF = float("inf")


def main() -> None:
    s = int(sys.argv[1]) if len(sys.argv) > 1 else 0
    adj = [[] for _ in range(N)]
    for u, v, w in EDGES:
        adj[u].append((v, w))
        adj[v].append((u, w))
    dist = [INF] * N
    pred = [-1] * N
    done = [False] * N
    dist[s] = 0
    print(f"Dijkstra from {s}")
    for _ in range(N):
        u = -1
        for x in range(N):                     # EXTRACTMIN
            if not done[x] and dist[x] < INF and (u == -1 or dist[x] < dist[u]):
                u = x
        if u == -1:
            break
        done[u] = True
        relaxed = []
        for v, w in adj[u]:
            if dist[u] + w < dist[v]:          # u->v is tense: relax it (DECREASEKEY)
                dist[v] = dist[u] + w
                pred[v] = u
                relaxed.append(f"{v}:{dist[v]}")
        print(f"  scan {u} (dist {dist[u]}); relaxed {', '.join(relaxed) if relaxed else 'nothing'}")
    print("shortest path tree:")
    for v in range(N):
        if dist[v] == INF:
            print(f"  {v}: unreachable")
            continue
        path, x = [v], v
        while x != s:
            x = pred[x]
            path.append(x)
        print(f"  {v}: dist {dist[v]:>2}, path {' -> '.join(map(str, reversed(path)))}")


if __name__ == "__main__":
    main()

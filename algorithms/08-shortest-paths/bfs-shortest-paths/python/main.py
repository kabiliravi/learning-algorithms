"""Breadth-first search: shortest paths in an unweighted directed graph
(Erickson, Algorithms, Section 8.4).

Usage: python main.py [S]   -- source vertex S (default 0).
"""
import sys
from collections import deque

N = 8
EDGES = [(0, 1), (0, 2), (1, 3), (2, 3), (2, 4), (3, 5), (4, 5), (5, 6), (4, 6), (6, 0)]


def bfs(s: int, adj: list[list[int]]):
    dist = [-1] * N          # -1 = infinity (unreachable)
    pred = [-1] * N
    dist[s] = 0
    queue = deque([s])
    while queue:
        u = queue.popleft()
        for v in adj[u]:
            if dist[v] == -1:            # v is tense: dist(u) + 1 < dist(v) = infinity
                dist[v] = dist[u] + 1
                pred[v] = u
                queue.append(v)
    return dist, pred


def main() -> None:
    s = int(sys.argv[1]) if len(sys.argv) > 1 else 0
    adj = [[] for _ in range(N)]
    for u, v in EDGES:
        adj[u].append(v)
    dist, pred = bfs(s, adj)
    print(f"BFS shortest paths from {s} (V={N}, E={len(EDGES)})")
    for v in range(N):
        if dist[v] == -1:
            print(f"  {v}: unreachable")
            continue
        path, x = [v], v
        while x != s:
            x = pred[x]
            path.append(x)
        print(f"  {v}: dist {dist[v]}, path {' -> '.join(map(str, reversed(path)))}")


if __name__ == "__main__":
    main()

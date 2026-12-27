"""Edmonds-Karp maximum flow: always augment along a shortest (fewest-edges) residual path,
found by breadth-first search (Erickson, Algorithms, Section 10.6).

Usage: python main.py   -- runs on a built-in flow network, s = 0, t = 5.
At most O(VE) augmentations, so O(VE^2) time overall, independent of the capacities.
"""
from collections import deque

N, S, T = 6, 0, 5
EDGES = [(0, 1, 16), (0, 2, 13), (1, 2, 10), (2, 1, 4), (1, 3, 12), (3, 2, 9), (2, 4, 14), (4, 3, 7), (3, 5, 20), (4, 5, 4)]


def bfs_path(res: list[list[int]]) -> list[int] | None:
    parent = [-1] * N
    parent[S] = S
    queue = deque([S])
    while queue:
        u = queue.popleft()
        for v in range(N):
            if res[u][v] > 0 and parent[v] == -1:
                parent[v] = u
                queue.append(v)
    if parent[T] == -1:
        return None
    path = [T]
    while path[-1] != S:
        path.append(parent[path[-1]])
    return path[::-1]


def main() -> None:
    res = [[0] * N for _ in range(N)]
    for u, v, c in EDGES:
        res[u][v] += c
    print(f"Edmonds-Karp on V={N}, E={len(EDGES)}, s={S}, t={T}")
    total, rounds = 0, 0
    while (path := bfs_path(res)) is not None:
        b = min(res[path[i]][path[i + 1]] for i in range(len(path) - 1))
        for i in range(len(path) - 1):
            res[path[i]][path[i + 1]] -= b
            res[path[i + 1]][path[i]] += b
        total += b
        rounds += 1
        print(f"  augmentation {rounds}: {' -> '.join(map(str, path))} ({len(path) - 1} edges) by {b}")
    print(f"maximum flow value {total} after {rounds} augmentations")
    flows = []
    for u, v, c in EDGES:
        f = max(0, c - res[u][v])          # flow on u->v (antiparallel pairs share a residual cell)
        flows.append(f"{u}->{v}:{min(f, c)}/{c}")
    print("edge flows: " + ", ".join(flows))


if __name__ == "__main__":
    main()

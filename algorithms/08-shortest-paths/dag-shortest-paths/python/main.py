"""Single-source shortest paths in a DAG: relax edges in topological order
(Erickson, Algorithms, Section 8.5). Negative edge weights are fine.

Usage: python main.py [S]   -- source vertex S (default 0).
"""
import sys

N = 8
EDGES = [(0, 1, 5), (0, 2, 3), (1, 2, 2), (1, 3, 1), (2, 3, 7), (2, 4, 4), (2, 5, 2),
         (3, 4, -1), (3, 5, 1), (4, 5, -2), (6, 0, 1), (6, 7, 4)]


def main() -> None:
    s = int(sys.argv[1]) if len(sys.argv) > 1 else 0
    adj = [[] for _ in range(N)]
    for u, v, w in EDGES:
        adj[u].append((v, w))
    # Topological order = reverse DFS postorder.
    seen, post = [False] * N, []

    def dfs(v: int) -> None:
        seen[v] = True
        for w, _ in adj[v]:
            if not seen[w]:
                dfs(w)
        post.append(v)

    for v in range(N):
        if not seen[v]:
            dfs(v)
    order = post[::-1]
    dist = [None] * N            # None = infinity
    pred = [-1] * N
    dist[s] = 0
    for u in order:              # every edge into u has been relaxed before u's edges
        if dist[u] is None:
            continue
        for v, w in adj[u]:
            if dist[v] is None or dist[u] + w < dist[v]:   # u->v is tense: relax it
                dist[v] = dist[u] + w
                pred[v] = u
    print(f"DAG shortest paths from {s}; topological order {order}")
    for v in range(N):
        if dist[v] is None:
            print(f"  {v}: unreachable")
            continue
        path, x = [v], v
        while x != s:
            x = pred[x]
            path.append(x)
        print(f"  {v}: dist {dist[v]:>2}, path {' -> '.join(map(str, reversed(path)))}")


if __name__ == "__main__":
    main()

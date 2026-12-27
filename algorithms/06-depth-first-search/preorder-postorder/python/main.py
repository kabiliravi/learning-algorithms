"""Depth-first search: preorder, postorder, clock times and edge classification
(Erickson, Algorithms, Section 6.1).

Usage: python main.py   -- runs DFSALL on a built-in directed graph.
"""

N = 8
EDGES = [(0, 1), (0, 2), (0, 4), (0, 5), (1, 3), (2, 3), (2, 6), (3, 4), (4, 1), (5, 6), (6, 7), (7, 5)]


def main() -> None:
    adj = [[] for _ in range(N)]
    for u, v in EDGES:
        adj[u].append(v)
    pre, post, parent = [0] * N, [0] * N, [-1] * N
    preorder, postorder = [], []
    clock = 0

    def dfs(v: int) -> None:
        nonlocal clock
        clock += 1
        pre[v] = clock                     # v becomes active
        preorder.append(v)
        for w in adj[v]:
            if pre[w] == 0:
                parent[w] = v
                dfs(w)
        clock += 1
        post[v] = clock                    # v is finished
        postorder.append(v)

    for v in range(N):                     # DFSALL
        if pre[v] == 0:
            dfs(v)
    print(f"DFS of a directed graph with V={N}, E={len(EDGES)}")
    for v in range(N):
        print(f"  vertex {v}: [pre {pre[v]:>2}, post {post[v]:>2}] parent {parent[v]}")
    print(f"preorder  {preorder}")
    print(f"postorder {postorder}")
    for u, v in EDGES:                     # compare the active intervals [pre, post]
        if parent[v] == u:
            kind = "tree"
        elif pre[u] < pre[v] and post[v] < post[u]:
            kind = "forward"               # v is a proper descendant of u
        elif pre[v] <= pre[u] and post[u] <= post[v]:
            kind = "back"                  # v is an ancestor of u: a directed cycle
        else:
            kind = "cross"                 # v finished before u started
        print(f"  edge {u}->{v}: {kind}")


if __name__ == "__main__":
    main()

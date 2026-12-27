"""Topological sort of a DAG by reversing the DFS postorder (Erickson, Algorithms, Section 6.3).

Usage: python main.py   -- sorts a built-in DAG of tasks with dependencies.
"""

TASKS = ["shop", "chop", "boil", "mix", "serve", "bake", "preheat", "grease"]
EDGES = [(0, 1), (0, 2), (1, 3), (2, 3), (3, 4), (2, 5), (5, 4), (6, 5), (6, 7), (7, 4)]


def topological_sort(n: int, adj: list[list[int]]) -> list[int]:
    seen = [False] * n
    postorder = []

    def dfs(v: int) -> None:
        seen[v] = True
        for w in adj[v]:
            if not seen[w]:
                dfs(w)
        postorder.append(v)          # v finishes after everything it can reach

    for v in range(n):
        if not seen[v]:
            dfs(v)
    return postorder[::-1]           # reverse postorder: every edge u->v has u before v


def main() -> None:
    n = len(TASKS)
    adj = [[] for _ in range(n)]
    for u, v in EDGES:
        adj[u].append(v)
    order = topological_sort(n, adj)
    position = {v: i for i, v in enumerate(order)}
    print("Topological sort (reverse postorder)")
    print("edges: " + ", ".join(f"{TASKS[u]}->{TASKS[v]}" for u, v in EDGES))
    print(f"order (vertex ids): {order}")
    print("order (names): " + " ".join(TASKS[v] for v in order))
    ok = all(position[u] < position[v] for u, v in EDGES)
    print(f"every edge points forward: {'yes' if ok else 'no'}")


if __name__ == "__main__":
    main()

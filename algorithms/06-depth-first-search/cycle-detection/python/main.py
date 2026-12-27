"""Detecting directed cycles with depth-first search (Erickson, Algorithms, Section 6.2).

Usage: python main.py   -- checks a cyclic graph and a DAG; prints a cycle if one exists.
"""
import sys

sys.setrecursionlimit(10000)
GRAPHS = [
    ("cyclic", 8, [(0, 1), (0, 2), (0, 4), (0, 5), (1, 3), (2, 3), (2, 6), (3, 4), (4, 1), (5, 6), (6, 7), (7, 5)]),
    ("dag", 8, [(0, 1), (0, 2), (1, 3), (2, 3), (3, 4), (2, 5), (5, 4), (6, 5), (6, 7), (7, 4)]),
    ("self-loop", 2, [(0, 1), (1, 1)]),
]


def find_cycle(n: int, edges: list[tuple[int, int]]) -> list[int] | None:
    adj = [[] for _ in range(n)]
    for u, v in edges:
        adj[u].append(v)
    status = ["new"] * n
    parent = [-1] * n

    def dfs(v: int) -> list[int] | None:
        status[v] = "active"
        for w in adj[v]:
            if status[w] == "active":           # back edge v->w closes a cycle w ~> v -> w
                cycle, x = [v], v
                while x != w:
                    x = parent[x]
                    cycle.append(x)
                return list(reversed(cycle)) + [w]
            if status[w] == "new":
                parent[w] = v
                found = dfs(w)
                if found:
                    return found
        status[v] = "finished"
        return None

    for v in range(n):
        if status[v] == "new":
            found = dfs(v)
            if found:
                return found
    return None


def main() -> None:
    print("Directed cycle detection")
    for name, n, edges in GRAPHS:
        cycle = find_cycle(n, edges)
        if cycle is None:
            print(f"{name}: acyclic (a DAG)")
        else:
            print(f"{name}: cycle {' -> '.join(map(str, cycle))}")


if __name__ == "__main__":
    main()

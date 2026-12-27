"""Hamiltonian cycle by backtracking (Erickson, Algorithms, Section 12.11).

Usage: python main.py   -- searches two built-in graphs.
HAMILTONIANCYCLE is NP-hard (reduction from VertexCover with edge gadgets). The search extends a
path from vertex 0, trying neighbors in increasing order, and counts recursive calls.
"""

GRAPHS = [
    ("cube Q3", 8, [(0, 1), (1, 3), (3, 2), (2, 0), (4, 5), (5, 7), (7, 6), (6, 4), (0, 4), (1, 5), (2, 6), (3, 7)]),
    ("Petersen graph", 10, [(0, 1), (1, 2), (2, 3), (3, 4), (4, 0), (0, 5), (1, 6), (2, 7), (3, 8), (4, 9),
                            (5, 7), (7, 9), (9, 6), (6, 8), (8, 5)]),
]


def hamiltonian_cycle(n: int, edges: list[tuple[int, int]]):
    adj = [[] for _ in range(n)]
    for u, v in edges:
        adj[u].append(v)
        adj[v].append(u)
    for a in adj:
        a.sort()
    path, used = [0], [False] * n
    used[0] = True
    calls = 0

    def extend() -> bool:
        nonlocal calls
        calls += 1
        u = path[-1]
        if len(path) == n:
            return 0 in adj[u]                # close the cycle
        for v in adj[u]:
            if not used[v]:
                used[v] = True
                path.append(v)
                if extend():
                    return True
                path.pop()
                used[v] = False
        return False

    return (path + [0] if extend() else None), calls


def main() -> None:
    for name, n, edges in GRAPHS:
        cycle, calls = hamiltonian_cycle(n, edges)
        if cycle is None:
            print(f"{name}: no Hamiltonian cycle ({calls} recursive calls)")
        else:
            print(f"{name}: Hamiltonian cycle {' -> '.join(map(str, cycle))} ({calls} recursive calls)")


if __name__ == "__main__":
    main()

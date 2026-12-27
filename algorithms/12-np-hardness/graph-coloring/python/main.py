"""3-coloring by backtracking (Erickson, Algorithms, Section 12.10).

Usage: python main.py   -- tries to 3-color three built-in graphs.
3COLOR is NP-hard (reduction from 3SAT with variable and clause gadgets); backtracking is exponential
in the worst case. Vertices are colored in index order, colors tried in order 0, 1, 2.
"""

GRAPHS = [
    ("Petersen graph", 10, [(0, 1), (1, 2), (2, 3), (3, 4), (4, 0), (0, 5), (1, 6), (2, 7), (3, 8), (4, 9),
                            (5, 7), (7, 9), (9, 6), (6, 8), (8, 5)]),
    ("K4", 4, [(0, 1), (0, 2), (0, 3), (1, 2), (1, 3), (2, 3)]),
    ("wheel W5 (hub 0 + 5-cycle)", 6, [(0, 1), (0, 2), (0, 3), (0, 4), (0, 5), (1, 2), (2, 3), (3, 4), (4, 5), (5, 1)]),
]
NAMES = ["red", "green", "blue"]


def three_color(n: int, edges: list[tuple[int, int]]):
    adj = [[] for _ in range(n)]
    for u, v in edges:
        adj[u].append(v)
        adj[v].append(u)
    color = [-1] * n
    calls = 0

    def extend(v: int) -> bool:
        nonlocal calls
        calls += 1
        if v == n:
            return True
        for c in range(3):
            if all(color[w] != c for w in adj[v]):
                color[v] = c
                if extend(v + 1):
                    return True
        color[v] = -1
        return False

    ok = extend(0)
    return (color if ok else None), calls


def main() -> None:
    for name, n, edges in GRAPHS:
        coloring, calls = three_color(n, edges)
        if coloring is None:
            print(f"{name}: NOT 3-colorable ({calls} recursive calls)")
        else:
            print(f"{name}: 3-colorable ({calls} recursive calls)")
            print("  " + ", ".join(f"{v}={NAMES[c]}" for v, c in enumerate(coloring)))


if __name__ == "__main__":
    main()

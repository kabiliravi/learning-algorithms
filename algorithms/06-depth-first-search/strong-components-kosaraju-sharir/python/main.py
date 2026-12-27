"""Strong components in linear time: Kosaraju and Sharir's two-pass algorithm
(Erickson, Algorithms, Sections 6.5-6.6).

Usage: python main.py   -- runs on a built-in directed graph.
"""

N = 8
EDGES = [(0, 1), (1, 2), (2, 0), (2, 3), (3, 4), (4, 5), (5, 3), (6, 5), (6, 7), (7, 6)]


def kosaraju_sharir(n: int, edges: list[tuple[int, int]]):
    adj = [[] for _ in range(n)]
    radj = [[] for _ in range(n)]
    for u, v in edges:
        adj[u].append(v)
        radj[v].append(u)
    # Pass 1: DFS of rev(G), pushing vertices in postorder.
    seen, stack = [False] * n, []

    def dfs_rev(v: int) -> None:
        seen[v] = True
        for w in radj[v]:
            if not seen[w]:
                dfs_rev(w)
        stack.append(v)

    for v in range(n):
        if not seen[v]:
            dfs_rev(v)
    # Pass 2: pop vertices; each search in G from an unlabeled vertex peels off one sink component.
    root = [-1] * n
    components = []

    def label(v: int, r: int, comp: list[int]) -> None:
        root[v] = r
        comp.append(v)
        for w in adj[v]:
            if root[w] == -1:
                label(w, r, comp)

    while stack:
        v = stack.pop()
        if root[v] == -1:
            comp = []
            label(v, v, comp)
            components.append(sorted(comp))
    return root, components


def main() -> None:
    root, comps = kosaraju_sharir(N, EDGES)
    cid = {}
    for i, c in enumerate(comps):
        for v in c:
            cid[v] = i
    print("Strong components (Kosaraju-Sharir)")
    print(f"{len(comps)} components, found sink-first:")
    for i, c in enumerate(comps):
        print(f"  C{i}: {c}")
    print(f"root label of each vertex: {root}")
    dag = sorted({(cid[u], cid[v]) for u, v in EDGES if cid[u] != cid[v]})
    print("condensation DAG edges: " + ", ".join(f"C{a}->C{b}" for a, b in dag))


if __name__ == "__main__":
    main()

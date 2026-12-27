"""Strong components in one depth-first search: Tarjan's algorithm with low values
(Erickson, Algorithms, Section 6.6).

Usage: python main.py   -- runs on a built-in directed graph.
"""

N = 8
EDGES = [(0, 1), (1, 2), (2, 0), (2, 3), (3, 4), (4, 5), (5, 3), (6, 5), (6, 7), (7, 6)]


def tarjan(n: int, edges: list[tuple[int, int]]):
    adj = [[] for _ in range(n)]
    for u, v in edges:
        adj[u].append(v)
    pre = [0] * n          # preorder time, 0 = not yet visited
    low = [0] * n          # smallest pre of a vertex reachable through the DFS subtree + one edge
    on_stack = [False] * n
    stack, components, clock = [], [], 0

    def dfs(v: int) -> None:
        nonlocal clock
        clock += 1
        pre[v] = low[v] = clock
        stack.append(v)
        on_stack[v] = True
        for w in adj[v]:
            if pre[w] == 0:
                dfs(w)
                low[v] = min(low[v], low[w])
            elif on_stack[w]:              # w is in a component that is not finished yet
                low[v] = min(low[v], pre[w])
        if low[v] == pre[v]:               # v is the root of a strong component
            comp = []
            while True:
                w = stack.pop()
                on_stack[w] = False
                comp.append(w)
                if w == v:
                    break
            components.append(sorted(comp))

    for v in range(n):
        if pre[v] == 0:
            dfs(v)
    return pre, low, components


def main() -> None:
    pre, low, comps = tarjan(N, EDGES)
    print("Strong components (Tarjan)")
    print(f"pre {pre}")
    print(f"low {low}")
    print(f"{len(comps)} components, found sink-first:")
    for i, c in enumerate(comps):
        print(f"  C{i}: {c}")


if __name__ == "__main__":
    main()

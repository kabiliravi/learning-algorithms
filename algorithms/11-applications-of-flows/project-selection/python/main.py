"""Project selection (maximum-weight closure) via minimum cut (Erickson, Algorithms, Section 11.7).

Usage: python main.py   -- picks the most profitable set of projects closed under prerequisites.
Network: s -> p (profit p) for profits > 0, p -> t (cost |p|) for profits < 0, i -> j (inf) if i needs j.
Best profit = (sum of positive profits) - (min cut); chosen projects = source side of the cut.
"""

NAMES = ["app", "website", "servers", "design", "database", "api", "ads", "license"]
PROFIT = [8, 6, -4, -3, -5, 2, 1, -3]
NEEDS = [(0, 2), (0, 3), (1, 3), (1, 4), (5, 4), (6, 7)]   # (i, j): doing i requires doing j


def max_flow(cap: list[list[int]], s: int, t: int) -> int:
    """Edmonds-Karp on a capacity matrix; cap is turned into the residual matrix in place."""
    n, total = len(cap), 0
    while True:
        parent = [-1] * n
        parent[s] = s
        queue = [s]
        for u in queue:
            for v in range(n):
                if cap[u][v] > 0 and parent[v] == -1:
                    parent[v] = u
                    queue.append(v)
        if parent[t] == -1:
            return total
        b, v = None, t
        while v != s:
            b = cap[parent[v]][v] if b is None else min(b, cap[parent[v]][v])
            v = parent[v]
        v = t
        while v != s:
            cap[parent[v]][v] -= b
            cap[v][parent[v]] += b
            v = parent[v]
        total += b

def main() -> None:
    k = len(NAMES)
    s, t, n = k, k + 1, k + 2
    big = sum(abs(p) for p in PROFIT) + 1
    cap = [[0] * n for _ in range(n)]
    for i, p in enumerate(PROFIT):
        if p > 0:
            cap[s][i] = p
        elif p < 0:
            cap[i][t] = -p
    for i, j in NEEDS:
        cap[i][j] = big
    positive = sum(p for p in PROFIT if p > 0)
    cut = max_flow(cap, s, t)
    reach = [False] * n
    reach[s] = True
    stack = [s]
    while stack:
        u = stack.pop()
        for v in range(n):
            if cap[u][v] > 0 and not reach[v]:
                reach[v] = True
                stack.append(v)
    chosen = [i for i in range(k) if reach[i]]
    print("Project selection")
    print("  " + ", ".join(f"{NAMES[i]}({PROFIT[i]:+d})" for i in range(k)))
    print("  prerequisites: " + ", ".join(f"{NAMES[i]} needs {NAMES[j]}" for i, j in NEEDS))
    print(f"positive profit {positive} - min cut {cut} = best profit {positive - cut}")
    print(f"chosen projects: {', '.join(NAMES[i] for i in chosen) if chosen else 'none'} "
          f"(profit {sum(PROFIT[i] for i in chosen)})")


if __name__ == "__main__":
    main()

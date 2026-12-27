"""Baseball elimination via maximum flow (Erickson, Algorithms, Section 11.6).

Usage: python main.py   -- tests every team of a built-in division for elimination.
Team x can still finish first iff the remaining games among the other teams can be split so
that no team i passes W[x] + R[x]: network s -> game{i,j} (g_ij) -> i, j (inf), i -> t (W[x]+R[x]-W[i]).
"""

TEAMS = ["NewYork", "Baltimore", "Boston", "Toronto", "Detroit"]
WINS = [75, 71, 69, 63, 49]
LEFT = [28, 28, 27, 27, 27]               # remaining games (some outside the division)
GAMES = [[0, 3, 8, 7, 3],
         [3, 0, 2, 7, 7],
         [8, 2, 0, 0, 3],
         [7, 7, 0, 0, 3],
         [3, 7, 3, 3, 0]]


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

def check(x: int) -> None:
    k = len(TEAMS)
    best = WINS[x] + LEFT[x]
    for i in range(k):
        if WINS[i] > best:
            print(f"  {TEAMS[x]:<9} eliminated trivially: {TEAMS[i]} already has {WINS[i]} > {best} wins")
            return
    others = [i for i in range(k) if i != x]
    pairs = [(i, j) for a, i in enumerate(others) for j in others[a + 1:] if GAMES[i][j] > 0]
    n = 2 + len(pairs) + k
    s, t = 0, n - 1
    team = lambda i: 1 + len(pairs) + i
    big = sum(LEFT) + 1
    cap = [[0] * n for _ in range(n)]
    for g, (i, j) in enumerate(pairs):
        cap[s][1 + g] = GAMES[i][j]
        cap[1 + g][team(i)] = big
        cap[1 + g][team(j)] = big
    for i in others:
        cap[team(i)][t] = best - WINS[i]
    needed = sum(GAMES[i][j] for i, j in pairs)
    flow = max_flow(cap, s, t)
    if flow == needed:
        print(f"  {TEAMS[x]:<9} can still win (max {best} wins; all {needed} other games fit)")
        return
    # Certificate: teams on the source side of the minimum cut.
    reach = [False] * n
    reach[s] = True
    stack = [s]
    while stack:
        u = stack.pop()
        for v in range(n):
            if cap[u][v] > 0 and not reach[v]:
                reach[v] = True
                stack.append(v)
    group = [i for i in others if reach[team(i)]]
    w = sum(WINS[i] for i in group)
    g = sum(GAMES[i][j] for a, i in enumerate(group) for j in group[a + 1:])
    print(f"  {TEAMS[x]:<9} eliminated (max {best} wins; flow {flow} < {needed} games)")
    print(f"            certificate {{{', '.join(TEAMS[i] for i in group)}}}: "
          f"{w} wins + {g} games = {w + g} > {len(group)} x {best} = {len(group) * best}")


def main() -> None:
    print("Baseball elimination")
    for x in range(len(TEAMS)):
        check(x)


if __name__ == "__main__":
    main()

"""Flow decomposition: every (s,t)-flow is a sum of at most E path flows and cycle flows
(Erickson, Algorithms, Section 10.5).

Usage: python main.py   -- decomposes a built-in feasible flow (s = 0, t = 5) that contains a cycle.
"""

N, S, T = 6, 0, 5
FLOW = [(0, 1, 5), (0, 2, 3), (1, 2, 1), (1, 3, 4), (2, 4, 6), (3, 2, 2), (3, 5, 6), (4, 3, 4), (4, 5, 2)]


def main() -> None:
    f = [[0] * N for _ in range(N)]
    for u, v, x in FLOW:
        f[u][v] = x
    for v in range(N):                       # check conservation
        if v not in (S, T):
            assert sum(f[u][v] for u in range(N)) == sum(f[v][w] for w in range(N))
    value = sum(f[S])
    print(f"Decomposing a flow of value {value} on {len(FLOW)} edges (s={S}, t={T})")
    pieces = 0
    while True:
        if sum(f[S]) > 0:
            start = S
        else:
            start = next((v for v in range(N) if sum(f[v]) > 0), -1)
            if start == -1:
                break
        walk, pos = [start], {start: 0}
        kind = None
        while kind is None:
            u = walk[-1]
            if u == T and start == S:
                kind = "path"
                break
            v = next(w for w in range(N) if f[u][w] > 0)   # follow any edge that carries flow
            if v in pos:                                    # closed a directed cycle
                walk = walk[pos[v]:] + [v]
                kind = "cycle"
            else:
                pos[v] = len(walk)
                walk.append(v)
        b = min(f[walk[i]][walk[i + 1]] for i in range(len(walk) - 1))
        for i in range(len(walk) - 1):
            f[walk[i]][walk[i + 1]] -= b
        pieces += 1
        print(f"  {kind:<5} {' -> '.join(map(str, walk))} carries {b}")
    print(f"{pieces} pieces (at most E = {len(FLOW)}); each removal zeroes at least one edge")


if __name__ == "__main__":
    main()

"""Maximum bipartite matching via maximum flow (Erickson, Algorithms, Section 11.3).

Usage: python main.py   -- matches workers to jobs they are qualified for.
Network: s -> each worker (cap 1), worker -> qualified job (cap 1), each job -> t (cap 1).
"""

WORKERS = ["Ana", "Ben", "Cai", "Dee"]
JOBS = ["cook", "driver", "medic", "pilot"]
CAN_DO = [(0, 0), (0, 1), (1, 0), (2, 0), (2, 1), (3, 2), (3, 3)]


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
    nl, nr = len(WORKERS), len(JOBS)
    n = nl + nr + 2
    s, t = 0, n - 1                        # workers are 1..nl, jobs are nl+1..nl+nr
    cap = [[0] * n for _ in range(n)]
    for i in range(nl):
        cap[s][1 + i] = 1
    for j in range(nr):
        cap[1 + nl + j][t] = 1
    for i, j in CAN_DO:
        cap[1 + i][1 + nl + j] = 1
    size = max_flow(cap, s, t)
    print(f"Bipartite matching: {nl} workers, {nr} jobs, {len(CAN_DO)} qualifications")
    print(f"maximum matching size = {size}")
    for i, j in CAN_DO:
        if cap[1 + i][1 + nl + j] == 0:     # unit edge saturated -> in the matching
            print(f"  {WORKERS[i]} -> {JOBS[j]}")
    unmatched = [WORKERS[i] for i in range(nl) if cap[s][1 + i] == 1]
    print(f"unmatched workers: {', '.join(unmatched) if unmatched else 'none'}")
    # Certificate from the minimum cut: the workers A reachable from s in the residual graph
    # have neighborhood N(A) = the reachable jobs, and |A| - |N(A)| = number of unmatched workers.
    reach = [False] * n
    reach[s] = True
    stack = [s]
    while stack:
        u = stack.pop()
        for v in range(n):
            if cap[u][v] > 0 and not reach[v]:
                reach[v] = True
                stack.append(v)
    a = [WORKERS[i] for i in range(nl) if reach[1 + i]]
    na = [JOBS[j] for j in range(nr) if reach[1 + nl + j]]
    if len(a) > len(na):
        print(f"Hall violation: {{{', '.join(a)}}} can only do {{{', '.join(na)}}}, so no perfect matching exists")
    else:
        print("the matching is perfect")


if __name__ == "__main__":
    main()

"""Tuple selection: exam scheduling with classes, rooms, time slots, and proctors as a
layered flow network (Erickson, Algorithms, Section 11.4).

Usage: python main.py   -- schedules a built-in instance.
Network layers: s -> class (1) -> big-enough room (1) -> time slot (1: one exam per room per slot)
-> available proctor (1: one exam per slot) -> t (LOAD: each proctor works at most LOAD exams).
"""

ENROLL = [30, 60, 45, 20]          # students in each class
ROOM_CAP = [50, 70, 25]            # seats in each room
SLOTS = 2
AVAIL = [[0], [0, 1], [1]]         # time slots each proctor can work
LOAD = 2                           # exams per proctor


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
    c, r, p = len(ENROLL), len(ROOM_CAP), len(AVAIL)
    # Node ids: s, classes, (room, slot) pairs, (proctor, slot) pairs, proctors, t.
    cls = lambda i: 1 + i
    room = lambda j: 1 + c + j
    rs = lambda j, k: 1 + c + r + j * SLOTS + k                 # room j in slot k
    ps = lambda q, k: 1 + c + r + r * SLOTS + q * SLOTS + k     # proctor q in slot k
    proc = lambda q: 1 + c + r + r * SLOTS + p * SLOTS + q
    n = 1 + c + r + r * SLOTS + p * SLOTS + p + 1
    s, t = 0, n - 1
    cap = [[0] * n for _ in range(n)]
    for i in range(c):
        cap[s][cls(i)] = 1
        for j in range(r):
            if ROOM_CAP[j] >= ENROLL[i]:
                cap[cls(i)][room(j)] = 1
    for j in range(r):
        for k in range(SLOTS):
            cap[room(j)][rs(j, k)] = 1                          # room j hosts one exam per slot
            for q in range(p):
                if k in AVAIL[q]:
                    cap[rs(j, k)][ps(q, k)] = 1
    for q in range(p):
        for k in range(SLOTS):
            cap[ps(q, k)][proc(q)] = 1                          # proctor q works one exam per slot
        cap[proc(q)][t] = LOAD
    orig = [row[:] for row in cap]
    scheduled = max_flow(cap, s, t)
    flow = [[max(0, orig[u][v] - cap[u][v]) for v in range(n)] for u in range(n)]
    print(f"Exam scheduling: {c} classes, {r} rooms, {SLOTS} slots, {p} proctors (load <= {LOAD})")
    print(f"exams scheduled = max flow = {scheduled} of {c}")
    for i in range(c):
        if flow[s][cls(i)] == 0:
            print(f"  class {i} ({ENROLL[i]} students): cannot be scheduled")
            continue
        path, u = [], cls(i)                                    # follow this class's unit of flow
        while u != t:
            v = next(w for w in range(n) if flow[u][w] > 0)
            flow[u][v] -= 1
            path.append(v)
            u = v
        j = path[0] - room(0)
        k = (path[1] - rs(0, 0)) % SLOTS
        q = (path[2] - ps(0, 0)) // SLOTS
        print(f"  class {i} ({ENROLL[i]} students): room {j} ({ROOM_CAP[j]} seats), slot {k}, proctor {q}")


if __name__ == "__main__":
    main()

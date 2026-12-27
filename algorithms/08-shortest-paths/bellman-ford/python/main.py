"""Bellman-Ford shortest paths with negative edges and negative-cycle detection
(Erickson, Algorithms, Section 8.7).

Usage: python main.py   -- runs on two built-in graphs (source 0).
Each pass relaxes every tense edge (in input order); after i passes dist(v) is at most the
length of the shortest walk to v with at most i edges. V-1 passes suffice unless a negative
cycle is reachable, in which case some edge is still tense afterward.
"""

N = 5
GOOD = [(0, 1, 6), (0, 2, 7), (1, 2, 8), (1, 3, 5), (1, 4, -4), (2, 3, -3), (2, 4, 9), (3, 1, -2), (4, 0, 2), (4, 3, 7)]
BAD = [(0, 1, 6), (0, 2, 7), (1, 2, 8), (1, 3, 5), (1, 4, -4), (2, 3, -3), (2, 4, 9), (3, 1, -2), (4, 0, 2), (4, 3, 1)]


def show(dist: list) -> str:
    return "[" + ", ".join("inf" if d is None else str(d) for d in dist) + "]"


def bellman_ford(name: str, edges: list[tuple[int, int, int]], s: int = 0) -> None:
    print(f"{name}: V={N}, E={len(edges)}, source {s}")
    dist = [None] * N
    pred = [-1] * N
    pred_w = [0] * N                         # weight of the edge pred[v]->v
    dist[s] = 0
    for i in range(1, N):
        changed = False
        for u, v, w in edges:
            if dist[u] is not None and (dist[v] is None or dist[u] + w < dist[v]):
                dist[v] = dist[u] + w          # relax the tense edge u->v
                pred[v], pred_w[v] = u, w
                changed = True
        print(f"  pass {i}: {show(dist)}")
        if not changed:
            print("  no tense edges left; stopping early")
            break
    for u, v, w in edges:                     # one more pass: anything still tense?
        if dist[u] is not None and (dist[v] is None or dist[u] + w < dist[v]):
            pred[v], pred_w[v] = u, w
            x = v
            for _ in range(N):                # walk back V times to land on the cycle
                x = pred[x]
            cycle, length, y = [x], pred_w[x], pred[x]
            while y != x:
                cycle.append(y)
                length += pred_w[y]
                y = pred[y]
            cycle.append(x)
            cycle.reverse()
            print(f"  edge {u}->{v} still tense: negative cycle {' -> '.join(map(str, cycle))} (length {length})")
            return
    print(f"  shortest distances {show(dist)}, predecessors {pred}")


def main() -> None:
    bellman_ford("graph A", GOOD)
    bellman_ford("graph B", BAD)


if __name__ == "__main__":
    main()

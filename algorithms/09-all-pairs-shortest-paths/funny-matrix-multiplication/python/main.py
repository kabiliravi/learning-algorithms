"""All-pairs shortest paths by min-plus ("funny") matrix multiplication with repeated squaring
(Erickson, Algorithms, Sections 9.6-9.7).

Usage: python main.py   -- runs on a built-in directed graph with negative edges.
D_l[u][v] = length of the shortest walk u ~> v with at most l edges. Since
D_{2l} = D_l (min,+) D_l, ceil(log2(V-1)) squarings give the answer: O(V^3 log V) time.
"""

N = 5
EDGES = [(0, 1, 6), (0, 2, 7), (1, 2, 8), (1, 3, 5), (1, 4, -4), (2, 3, -3), (2, 4, 9), (3, 1, -2), (4, 0, 2), (4, 3, 7)]
INF = None


def funny_multiply(a, b):
    """(a (min,+) b)[u][v] = min over x of a[u][x] + b[x][v]."""
    c = [[INF] * N for _ in range(N)]
    for u in range(N):
        for v in range(N):
            for x in range(N):
                if a[u][x] is not INF and b[x][v] is not INF:
                    s = a[u][x] + b[x][v]
                    if c[u][v] is INF or s < c[u][v]:
                        c[u][v] = s
    return c


def show(d) -> None:
    print("       " + "".join(f"{v:>5}" for v in range(N)))
    for u in range(N):
        print(f"  {u:>3}: " + "".join(f"{'inf' if x is INF else x:>5}" for x in d[u]))


def main() -> None:
    d = [[0 if u == v else INF for v in range(N)] for u in range(N)]   # D_1 = weights plus zero diagonal
    for u, v, w in EDGES:
        d[u][v] = w
    print(f"Min-plus repeated squaring on V={N}, E={len(EDGES)}")
    print("D_1 (at most 1 edge):")
    show(d)
    length = 1
    while length < N - 1:
        d = funny_multiply(d, d)
        length *= 2
        print(f"D_{length} (at most {length} edges):")
        show(d)
    print(f"{length} >= V-1 = {N - 1}, so D_{length} holds the shortest-path distances")


if __name__ == "__main__":
    main()

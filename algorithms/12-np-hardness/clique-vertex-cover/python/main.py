"""Independent set, clique, and vertex cover are the same problem in disguise
(Erickson, Algorithms, Section 12.9).

Usage: python main.py   -- brute-forces all three on a built-in graph.
S is independent in G  <=>  S is a clique in the complement of G  <=>  V \\ S is a vertex cover of G.
"""

N = 7
EDGES = [(0, 1), (0, 2), (1, 2), (1, 3), (2, 4), (3, 4), (3, 5), (4, 6), (5, 6), (2, 3)]


def best_subset(ok, maximize: bool) -> int:
    best = None
    for mask in range(1 << N):
        if ok(mask):
            size = bin(mask).count("1")
            if best is None or (size > bin(best).count("1") if maximize else size < bin(best).count("1")):
                best = mask
    return best


def members(mask: int) -> list[int]:
    return [v for v in range(N) if mask >> v & 1]


def main() -> None:
    adj = [[False] * N for _ in range(N)]
    for u, v in EDGES:
        adj[u][v] = adj[v][u] = True
    independent = lambda m: all(not adj[a][b] for a in members(m) for b in members(m) if a < b)
    clique = lambda m: all(adj[a][b] for a in members(m) for b in members(m) if a < b)
    co_clique = lambda m: all(not adj[a][b] for a in members(m) for b in members(m) if a < b)   # clique in complement
    cover = lambda m: all(m >> u & 1 or m >> v & 1 for u, v in EDGES)
    print(f"graph G: V={N}, E={len(EDGES)}; complement has {N * (N - 1) // 2 - len(EDGES)} edges")
    i = best_subset(independent, True)
    print(f"maximum independent set of G:   size {bin(i).count('1')} {members(i)}")
    c = best_subset(co_clique, True)
    print(f"maximum clique of complement:   size {bin(c).count('1')} {members(c)}")
    vc = best_subset(cover, False)
    print(f"minimum vertex cover of G:      size {bin(vc).count('1')} {members(vc)}")
    comp = ((1 << N) - 1) ^ i
    print(f"V minus the independent set:    size {bin(comp).count('1')} {members(comp)} "
          f"(is a cover: {'yes' if cover(comp) else 'no'})")
    k = best_subset(clique, True)
    print(f"maximum clique of G itself:     size {bin(k).count('1')} {members(k)}")


if __name__ == "__main__":
    main()

"""The reduction 3SAT -> MaxIndependentSet (Erickson, Algorithms, Section 12.7).

Usage: python main.py   -- reduces a built-in 3CNF formula and solves the graph by brute force.
One vertex per literal occurrence; a triangle per clause; an edge between every pair of
contradictory literals x and !x. The formula is satisfiable iff the graph has an independent
set of size k = number of clauses.
"""

N_VARS = 4
CLAUSES = [[1, 2, 3], [2, -3, -4], [-1, 3, 4], [1, -2, -4]]


def lit(l: int) -> str:
    return f"x{l}" if l > 0 else f"!x{-l}"


def main() -> None:
    k = len(CLAUSES)
    verts = [(c, l) for c, clause in enumerate(CLAUSES) for l in clause]   # vertex id = 3c + position
    n = len(verts)
    adj = [[False] * n for _ in range(n)]
    edges = 0
    for a in range(n):
        for b in range(a + 1, n):
            same_clause = verts[a][0] == verts[b][0]
            contradict = verts[a][1] == -verts[b][1]
            if same_clause or contradict:
                adj[a][b] = adj[b][a] = True
                edges += 1
    print("3CNF formula: " + " & ".join("(" + " | ".join(lit(l) for l in c) + ")" for c in CLAUSES))
    print(f"graph: {n} vertices (one per literal), {edges} edges, target k = {k}")
    best, best_mask = -1, 0
    for mask in range(1 << n):                                         # brute-force MaxIndSet
        members = [v for v in range(n) if mask >> v & 1]
        if any(adj[a][b] for i, a in enumerate(members) for b in members[i + 1:]):
            continue
        if len(members) > best:
            best, best_mask = len(members), mask
    chosen = [v for v in range(n) if best_mask >> v & 1]
    print(f"maximum independent set has size {best}: "
          + ", ".join(f"{lit(verts[v][1])} (clause {verts[v][0]})" for v in chosen))
    if best < k:
        print("size < k, so the formula is unsatisfiable")
        return
    value = [0] * (N_VARS + 1)                                         # unmentioned variables: false
    for v in chosen:
        l = verts[v][1]
        value[abs(l)] = 1 if l > 0 else 0
    ok = all(any(value[abs(l)] == (1 if l > 0 else 0) for l in c) for c in CLAUSES)
    print("size = k, so the formula is satisfiable: " + " ".join(f"x{i}={value[i]}" for i in range(1, N_VARS + 1))
          + f" (check: {'satisfied' if ok else 'NOT satisfied'})")


if __name__ == "__main__":
    main()

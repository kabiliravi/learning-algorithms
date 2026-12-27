"""Graph representations: adjacency lists vs adjacency matrix (Erickson, Algorithms, Sections 5.3-5.4).

Usage: python main.py   -- builds both structures for a sample undirected graph.
"""

N = 8
EDGES = [(0, 1), (0, 2), (1, 2), (1, 3), (2, 4), (3, 4), (3, 5), (6, 7)]


def main() -> None:
    adj = [[] for _ in range(N)]                 # adjacency lists: O(V + E) space
    mat = [[0] * N for _ in range(N)]            # adjacency matrix: O(V^2) space
    for u, v in EDGES:
        adj[u].append(v); adj[v].append(u)
        mat[u][v] = mat[v][u] = 1
    for lst in adj:
        lst.sort()
    print(f"Undirected graph with V={N}, E={len(EDGES)}")
    print("adjacency lists:")
    for v in range(N):
        print(f"  {v}: {' '.join(map(str, adj[v]))}")
    print("adjacency matrix:")
    for v in range(N):
        print("  " + " ".join(map(str, mat[v])))
    print("degrees: " + " ".join(f"{v}:{len(adj[v])}" for v in range(N)))
    print(f"sum of degrees = {sum(len(a) for a in adj)} = 2E")
    for u, v in [(3, 4), (0, 5)]:
        in_list = v in adj[u]                    # O(deg u) with a list
        in_mat = mat[u][v] == 1                  # O(1) with a matrix
        print(f"edge {u}-{v}? list: {'yes' if in_list else 'no'} (scanned {len(adj[u])} entries), matrix: {'yes' if in_mat else 'no'} (1 lookup)")
    print(f"storage: lists {N + 2 * len(EDGES)} cells, matrix {N * N} cells")


if __name__ == "__main__":
    main()

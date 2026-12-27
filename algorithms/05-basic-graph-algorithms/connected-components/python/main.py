"""Counting and labeling connected components with whatever-first search over all vertices
(Erickson, Algorithms, Section 5.6 "Disconnected Graphs").

Usage: python main.py   -- runs on a built-in graph with three components.
"""

N = 11
EDGES = [(0, 1), (0, 2), (1, 3), (2, 3), (3, 4), (4, 5), (5, 6), (4, 6), (7, 8), (8, 9)]


def count_and_label(adj: list[list[int]]) -> tuple[int, list[int]]:
    comp = [-1] * len(adj)
    count = 0
    for v in range(len(adj)):                  # WFSALL: start a new search at each unmarked vertex
        if comp[v] == -1:
            stack = [v]
            while stack:                       # any bag works; a stack is simplest
                u = stack.pop()
                if comp[u] == -1:
                    comp[u] = count
                    stack.extend(w for w in adj[u] if comp[w] == -1)
            count += 1
    return count, comp


def main() -> None:
    adj = [[] for _ in range(N)]
    for u, v in EDGES:
        adj[u].append(v); adj[v].append(u)
    count, comp = count_and_label(adj)
    print(f"Connected components of a graph with V={N}, E={len(EDGES)}")
    print(f"number of components: {count}")
    print(f"component label of each vertex: {comp}")
    for c in range(count):
        print(f"  component {c}: {[v for v in range(N) if comp[v] == c]}")
    for u, v in [(0, 6), (2, 8), (10, 10)]:
        print(f"connected({u}, {v})? {'yes' if comp[u] == comp[v] else 'no'}")


if __name__ == "__main__":
    main()

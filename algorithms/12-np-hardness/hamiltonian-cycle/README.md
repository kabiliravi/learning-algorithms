# Hamiltonian Cycle

> Erickson, *Algorithms*, Chapter 12 §12.11 "Hamiltonian Cycle" (from Vertex Cover; from 3SAT; variants and extensions)

## Problem

A **Hamiltonian cycle** visits every vertex of $G$ exactly once and returns
to its start. Does $G$ have one?

## Why it is NP-hard

**From Vertex Cover.** Replace each edge $uv$ of $G$ by a 12-vertex **edge
gadget**, a $2\times6$ grid. A Hamiltonian cycle can traverse that gadget in
exactly three ways, which encode "covered by $u$", "covered by $v$", or
"covered by both". Chain the gadgets of all edges at each vertex $v$ into a
path, and add $k$ **cover vertices** joined to the ends of every chain. The
resulting graph has a Hamiltonian cycle if and only if $G$ has a vertex cover
of size $k$.

**From 3SAT**, the book gives a direct construction: one long path per
variable, traversed left-to-right for *true* or right-to-left for *false*,
and one vertex per clause that can be inserted only into a correctly oriented
path.

## Variants

| Problem | Reduction |
| --- | --- |
| Directed Hamiltonian cycle | NP-hard by the same kind of construction |
| Hamiltonian path | add a new vertex adjacent to everything, or split one vertex |
| Traveling salesman (TSP) | give edges of $G$ weight $1$ and non-edges weight $2$; a tour of cost $V$ exists $\iff$ $G$ is Hamiltonian |
| Longest path / longest cycle | they contain Hamiltonian path / cycle as a special case |

## Backtracking

Extend a path from vertex $0$, trying unused neighbors in increasing order,
and accept when all $V$ vertices are on the path and the last one is
adjacent to $0$. In the worst case this takes $O(V!)$ time. The Held-Karp
dynamic program improves that to $O(2^V V^2)$.

## Run it

The 3-cube $Q_3$ has a Hamiltonian cycle (a Gray code), and the search finds
one after 11 calls. The **Petersen graph** is the classic example of a
graph that is 3-regular and 3-connected yet has no Hamiltonian cycle. The
search proves this by exhausting all 274 recursive calls.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main` |
| Java | `java java/Main.java` |
| Rust | `rustc -O -o main rust/main.rs && ./main` |
| Go | `go run go/main.go` |
| Python | `python python/main.py` |
| JavaScript | `node javascript/main.js` |

# Chapter 9: All-Pairs Shortest Paths

> Erickson, *Algorithms*, Chapter 9

The **all-pairs shortest path (APSP)** problem asks for the distance
$dist(u,v)$ between every pair of vertices, usually stored as a $V\times V$
matrix, together with a way to recover the paths: either a predecessor matrix
$pred(u,v)$ or a first-hop matrix $next(u,v)$.

## Concepts with code

| Concept | Book section | Idea | Time |
| --- | --- | --- | --- |
| [Johnson](johnson/) | §9.3 and §9.4 | Bellman-Ford potentials make every weight non-negative; then Dijkstra $V$ times | $O(VE + V^2\log V)$ |
| [Funny matrix multiplication](funny-matrix-multiplication/) | §9.5 to §9.7 | DP on the number of edges; squaring in the $(\min,+)$ semiring | $O(V^4)$ down to $O(V^3\log V)$ |
| [Floyd-Warshall](floyd-warshall/) | §9.8 | DP on the set of allowed intermediate vertices | $\Theta(V^3)$ |

All three programs use the same 5-vertex graph with negative edges, the one
from [Bellman-Ford](../08-shortest-paths/bellman-ford/), and print identical
distance matrices.

## Concepts explained here

### Lots of single sources (§9.2)

The obvious solution runs an SSSP algorithm from each vertex:

| SSSP algorithm | Restriction | APSP time |
| --- | --- | --- |
| BFS | unweighted | $O(VE)$ |
| DAG-SSSP | acyclic | $O(VE)$ |
| Dijkstra (Fibonacci heap) | $w \ge 0$ | $O(VE + V^2\log V)$ |
| Bellman-Ford | none | $O(V^2E)$, which is $O(V^4)$ when dense |

Johnson's reweighting trick brings the general case down to the cost of
Dijkstra.

### Summary

| Graph | Best choice here | Time |
| --- | --- | --- |
| sparse, $E = o(V^2)$ | Johnson | $O(VE + V^2\log V)$ |
| dense, $E = \Theta(V^2)$ | Floyd-Warshall | $\Theta(V^3)$ |

Whether APSP can be solved in "truly subcubic" time,
$O(V^{3-\varepsilon})$ for some $\varepsilon > 0$, is a major open problem.
The fastest known algorithms improve on $V^3$ by only subpolynomial factors,
and fine-grained complexity theory treats subcubic APSP as a conjecture.

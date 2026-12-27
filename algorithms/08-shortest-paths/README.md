# Chapter 8: Shortest Paths

> Erickson, *Algorithms*, Chapter 8

Given a directed graph $G=(V,E)$ with edge weights $w(u\to v)$ and a source
$s$, the **single-source shortest path (SSSP)** problem asks for the length
$dist(v)$ of the shortest path from $s$ to every vertex $v$, together with a
tree of those paths.

## Concepts with code

| Concept | Book section | Graphs | Time |
| --- | --- | --- | --- |
| [Breadth-first search](bfs-shortest-paths/) | §8.4 | unweighted | $O(V+E)$ |
| [DAG shortest paths](dag-shortest-paths/) | §8.5 | acyclic, any weights | $O(V+E)$ |
| [Dijkstra](dijkstra/) | §8.6 | non-negative weights | $O(E\log V)$ |
| [Bellman-Ford](bellman-ford/) | §8.7 | any weights; detects negative cycles | $O(VE)$ |

## Concepts explained here

### Shortest path trees (§8.1)

If every vertex is reachable from $s$ and there is no negative cycle, the
shortest paths from $s$ can be chosen to form a **shortest-path tree** rooted
at $s$. Any prefix of a shortest path is itself a shortest path. The
algorithms store the tree as predecessor pointers $pred(v)$.

### Negative edges (§8.2)

Negative edges are realistic, for example as costs that are really profits.
They do no harm unless they create a **negative cycle**. If a negative cycle
is reachable from $s$, then walking around it more times makes the length
arbitrarily small, so the shortest *walk* is undefined. The shortest *simple
path* is still well defined, but finding it is NP-hard.

### The only SSSP algorithm (§8.3)

Every algorithm in this chapter refines one framework, in which $dist(v)$ is
always an upper bound on the true distance:

```text
INITSSSP(s):                         RELAX(u->v):
  dist(s) <- 0;  pred(s) <- NULL       dist(v) <- dist(u) + w(u->v)
  for all vertices v != s              pred(v) <- u
      dist(v) <- infinity
      pred(v) <- NULL
```

An edge $u\to v$ is **tense** if

$$
dist(u) + w(u\to v) < dist(v).
$$

The generic algorithm is:

```text
GENERICSSSP(s):
  INITSSSP(s)
  while some edge is tense
      RELAX that edge
```

When no edge is tense, $dist(v)$ is the true shortest-path distance for every
$v$, and the $pred$ pointers form a shortest-path tree. The generic algorithm
terminates **if and only if** no negative cycle is reachable from $s$. The
algorithms differ only in *which* tense edge they relax next:

| Choice of the next edge | Algorithm |
| --- | --- |
| a FIFO queue of vertices | BFS (unit weights) or Moore's Bellman-Ford |
| topological order | DAG-SSSP |
| the vertex of minimum $dist$ | Dijkstra |
| all the edges, in rounds | Bellman-Ford |

All-pairs shortest paths are covered in
[Chapter 9](../09-all-pairs-shortest-paths/).

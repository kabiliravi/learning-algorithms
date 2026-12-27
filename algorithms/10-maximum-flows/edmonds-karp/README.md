# Edmonds-Karp: Shortest Augmenting Paths

> Erickson, *Algorithms*, Chapter 10 §10.6 "Edmonds and Karp's Algorithms": Fattest Augmenting Paths and Shortest Augmenting Paths

## Problem

Choose the augmenting paths in [Ford-Fulkerson](../ford-fulkerson/) so that
the running time does not depend on the capacities at all.

## Rule 1: fattest augmenting paths

Always augment along the path with the **largest bottleneck capacity**, found
with a variant of Dijkstra's algorithm. With integer capacities,

$$
O(E\log|f^*|)\ \text{augmentations}
\qquad\Longrightarrow\qquad
O(E^2\log V\log|f^*|)\ \text{time}.
$$

That is polynomial in the input size, but it still depends on the capacities.

## Rule 2: shortest augmenting paths (implemented here)

Always augment along a path with the **fewest edges**, found by
[breadth-first search](../../08-shortest-paths/bfs-shortest-paths/):

```text
EDMONDSKARP(G, s, t):
  f <- 0
  while BFS finds a shortest s->t path P in G_f
      push the bottleneck amount along P
  return f
```

**Key lemma.** The residual distance from $s$ to each vertex,
$dist_{G_f}(s,v)$, **never decreases**. Every augmentation saturates at
least one edge. Before an edge $u\to v$ can be saturated again, flow has to be
pushed back along $v\to u$, and that happens only after $dist(s,u)$ has grown
by at least $2$. So each edge becomes the bottleneck at most $V/2$ times:

$$
\#\text{augmentations} \le \tfrac{1}{2}\,VE = O(VE)
\qquad\Longrightarrow\qquad
T(V,E) = O(VE^2).
$$

This bound is **strongly polynomial**: it holds even when the capacities are
irrational.

## Run it

The program prints each shortest augmenting path with its length. The path
lengths never decrease, $3, 3, 4$, and the flow reaches $23$ after only $3$
augmentations, against $6$ for the DFS-based Ford-Fulkerson. Finally it
prints the flow on every edge as $f/c$.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main` |
| Java | `java java/Main.java` |
| Rust | `rustc -O -o main rust/main.rs && ./main` |
| Go | `go run go/main.go` |
| Python | `python python/main.py` |
| JavaScript | `node javascript/main.js` |

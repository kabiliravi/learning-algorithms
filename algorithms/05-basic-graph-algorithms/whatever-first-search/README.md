# Whatever-First Search

> Erickson, *Algorithms*, Chapter 5 §5.5 "Whatever-First Search" and §5.6 "Important Variants" (Stack: Depth-First; Queue: Breadth-First; Priority Queue: Best-First)

## Problem

Given a graph $G$ and a source vertex $s$, find every vertex reachable from
$s$, along with a spanning tree of the reachable vertices.

## How it works

Keep a **bag** of edges you have not explored yet. Each time you take an
edge out of the bag and it leads to a new vertex, mark that vertex and put all
of its edges into the bag:

```text
WHATEVERFIRSTSEARCH(s):
  put (∅, s) in bag
  while the bag is not empty
      take (p, v) from the bag
      if v is unmarked
          mark v
          parent(v) <- p
          for each edge vw
              put (v, w) into the bag
```

The edges $\big(\operatorname{parent}(v), v\big)$ form the
**whatever-first search tree** of the vertices reachable from $s$.

**What kind of bag you use decides which search you get.**

| Bag | Search | What the tree means |
| --- | --- | --- |
| Stack | depth-first-like search | an equivalent of recursive depth-first search ([Chapter 6](../../06-depth-first-search/)) |
| Queue | breadth-first search | every tree path has the fewest possible edges ([BFS shortest paths](../../08-shortest-paths/bfs-shortest-paths/)) |
| Priority queue keyed by edge weight | best-first search | a minimum spanning tree ([Jarník/Prim](../../07-minimum-spanning-trees/jarnik-prim/)) |

Keying the priority queue by distance from $s$ gives
[Dijkstra's algorithm](../../08-shortest-paths/dijkstra/). Keying it by the
narrowest edge on the path gives widest paths, which the
[Edmonds-Karp chapter](../../10-maximum-flows/edmonds-karp/) uses.

The program runs all three bags on the same weighted 7-vertex graph. With
the priority bag, the tree weight it prints is the MST weight.

## Correctness

**Lemma.** WFS marks every vertex reachable from $s$ and no other vertex.

**Proof sketch.** Suppose $v$ is reachable but never marked, and let
$s = v_0, v_1, \dots, v_k = v$ be a path. Let $v_i$ be the first unmarked vertex on
that path. When $v_{i-1}$ was marked, the edge $v_{i-1}v_i$ went into the bag,
and the loop runs until the bag is empty, so $v_i$ must have been taken out
and marked. That is a contradiction. $\square$

## Analysis

Each vertex is marked at most once. When it is marked, each of its edges is
inserted into the bag. So the bag receives $1 + 2E$ insertions in an
undirected graph, or $1 + E$ in a directed one. If insertion and removal take
$T$ time each, then

$$
\text{time} = O(V + E\cdot T).
$$

| Bag | $T$ | Total |
| --- | --- | --- |
| Stack or queue | $O(1)$ | $O(V+E)$ |
| Binary heap | $O(\log E)$ | $O(V + E\log E) = O(V + E\log V)$ |

For simplicity, these programs implement the priority queue as a linear scan.

## Run it

The optional argument is the start vertex, from 0 to 6.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main 0` |
| Java | `java java/Main.java 0` |
| Rust | `rustc -O -o main rust/main.rs && ./main 0` |
| Go | `go run go/main.go 0` |
| Python | `python python/main.py 0` |
| JavaScript | `node javascript/main.js 0` |

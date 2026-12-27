# Borůvka's Algorithm

> Erickson, *Algorithms*, Chapter 7 §7.3 "Borůvka's Algorithm"

## Problem

Given a connected undirected graph $G=(V,E)$ with edge weights
$w: E\to\mathbb{R}$, find a spanning tree $T$ that minimizes
$w(T)=\sum_{e\in T} w(e)$.

## How it works

Borůvka's algorithm (1926) is the oldest MST algorithm, and the book's
favorite. Start with the spanning forest $F$ that has no edges. In each
round, **every component of $F$ adds its lightest outgoing edge**. By the
[safe-edge lemma](../README.md#the-only-minimum-spanning-tree-algorithm),
each of those edges belongs to the MST.

```text
BORUVKA(V, E):
  F <- (V, empty)
  count <- COUNTANDLABEL(F)
  while count > 1
      ADDALLSAFEEDGES(E, F, count)
      count <- COUNTANDLABEL(F)
  return F

ADDALLSAFEEDGES(E, F, count):
  for i <- 1 to count
      S[i] <- NULL                   (lightest edge leaving component i)
  for each edge uv in E
      if comp(u) != comp(v)
          if S[comp(u)] = NULL or w(uv) < w(S[comp(u)])
              S[comp(u)] <- uv
          if S[comp(v)] = NULL or w(uv) < w(S[comp(v)])
              S[comp(v)] <- uv
  for i <- 1 to count
      if S[i] != NULL
          add S[i] to F
```

`COUNTANDLABEL` is a whatever-first search of $F$ that numbers its
components; see [connected components](../../05-basic-graph-algorithms/connected-components/).

## Analysis

Each round costs $O(V+E)=O(E)$. Every component merges with at least one
other component, so the number of components **at least halves** every round:

$$
\#\text{rounds} \le \lceil \log_2 V \rceil
\qquad\Longrightarrow\qquad
T(V,E) = O(E\log V).
$$

| Measure | Bound |
| --- | --- |
| Time | $O(E\log V)$ |
| Space | $O(V+E)$ |

The algorithm needs no priority queue and parallelizes naturally. On
planar graphs, where contracting edges keeps $E=O(V)$, it runs in $O(V)$
time.

## Ties

The proofs assume **distinct edge weights**, which make the MST unique. The
programs break ties between equal weights by edge index: edge $i$ is
"lighter" than edge $j$ when $(w_i, i) < (w_j, j)$ lexicographically. Without
a consistent tie-break, two components could each pick a different
equal-weight edge, and together those edges could close a cycle.

## Run it

The program uses the shared 7-vertex sample graph. It prints the components
and the safe edges of each round, and finishes in 2 rounds with total weight
$14$.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main` |
| Java | `java java/Main.java` |
| Rust | `rustc -O -o main rust/main.rs && ./main` |
| Go | `go run go/main.go` |
| Python | `python python/main.py` |
| JavaScript | `node javascript/main.js` |

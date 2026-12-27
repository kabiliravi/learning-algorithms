# Kruskal's Algorithm

> Erickson, *Algorithms*, Chapter 7 §7.5 "Kruskal's Algorithm"

## Problem

Find a minimum spanning tree of a connected, weighted, undirected graph.

## How it works

Scan all the edges in **increasing order of weight**. Add an edge if its
endpoints lie in different components of the current forest $F$, which makes
it the lightest edge leaving its component and therefore safe. Otherwise the
edge would close a cycle, so it is **useless** and you discard it.

```text
KRUSKAL(V, E):
  sort E by increasing weight
  F <- (V, empty)
  for each vertex v
      MAKESET(v)
  for i <- 1 to |E|
      uv <- i-th lightest edge in E
      if FIND(u) != FIND(v)
          UNION(u, v)
          add uv to F
  return F
```

## Union-find

The disjoint-set structure keeps track of the components of $F$. The programs
use **union by rank** and **path halving**. With those two heuristics, any
sequence of $m$ operations on $n$ elements runs in $O(m\,\alpha(n))$ time,
where $\alpha$ is the inverse Ackermann function, with $\alpha(n)\le 4$ for
every practical $n$.

## Analysis

$$
T(V,E) = \underbrace{O(E\log E)}_{\text{sorting}} + \underbrace{O(E\,\alpha(V))}_{\text{union-find}} = O(E\log V),
$$

because $\log E \le \log V^2 = 2\log V$.

| Measure | Bound |
| --- | --- |
| Time | $O(E\log V)$, dominated by sorting |
| Space | $O(V+E)$ |

If the edges arrive already sorted, or can be sorted in linear time, Kruskal
runs in $O(E\,\alpha(V))$.

## Run it

The program prints every edge in sorted order, marked *safe* or *useless*.
Ties go to the lower edge index. Six edges are added, for total weight $14$.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main` |
| Java | `java java/Main.java` |
| Rust | `rustc -O -o main rust/main.rs && ./main` |
| Go | `go run go/main.go` |
| Python | `python python/main.py` |
| JavaScript | `node javascript/main.js` |

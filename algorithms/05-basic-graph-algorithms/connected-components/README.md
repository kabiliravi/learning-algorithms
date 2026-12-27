# Connected Components

> Erickson, *Algorithms*, Chapter 5 §5.6 "Important Variants": Disconnected Graphs

## Problem

Count the **connected components** of an undirected graph $G$, and label every
vertex with the component that contains it. Two vertices belong to the same
component exactly when a path joins them. The programs also answer queries of
the form "are $u$ and $v$ connected?" in $O(1)$ time.

## How it works

A single [whatever-first search](../whatever-first-search/) from $s$ reaches
exactly $s$'s component. To cover the whole graph, start a new search at every
vertex that is still unmarked:

```text
COUNTANDLABEL(G):
  count <- 0
  for all vertices v:  unmark v
  for all vertices v
      if v is unmarked
          count <- count + 1
          LABELONE(v, count)          (a whatever-first search that labels
  return count                         every vertex it reaches with count)
```

The type of bag does not matter. These programs use a stack.

## Analysis

Each search spends $O(V_i + E_i)$ time on its component
$C_i = (V_i, E_i)$. The outer loop adds $O(V)$, so the total time is

$$
O\!\left(V + \sum_i (V_i + E_i)\right) = O(V + E).
$$

This *whatever-first search over all vertices* pattern (`WFSALL`) also gives
the right total running time for directed graphs, and it reappears as
`DFSALL` in [Chapter 6](../../06-depth-first-search/).

| Measure | Bound |
| --- | --- |
| Time | $O(V+E)$ |
| Space | $O(V)$ for the labels, plus the bag |

## Run it

The built-in graph has 11 vertices and three components, one of them the
isolated vertex 10.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main` |
| Java | `java java/Main.java` |
| Rust | `rustc -O -o main rust/main.rs && ./main` |
| Go | `go run go/main.go` |
| Python | `python python/main.py` |
| JavaScript | `node javascript/main.js` |

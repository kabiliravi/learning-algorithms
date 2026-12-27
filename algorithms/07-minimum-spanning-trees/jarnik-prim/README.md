# Jarník's (Prim's) Algorithm

> Erickson, *Algorithms*, Chapter 7 §7.4 "Jarník's ('Prim's') Algorithm"

## Problem

Find a minimum spanning tree of a connected, weighted, undirected graph.

## How it works

Grow a **single tree** $T$ outward from a start vertex $s$. At every step,
add the **lightest edge with exactly one endpoint in $T$**. That edge is safe
for $T$'s component, so it belongs to the MST. Jarník published the algorithm
in 1929, and Prim and Dijkstra rediscovered it independently.

```text
JARNIK(G, s):
  T <- {s}
  for each vertex v != s
      v.edge <- lightest edge from T to v, or NULL
  repeat V - 1 times
      v <- the vertex outside T with the lightest v.edge      (EXTRACTMIN)
      add v and v.edge to T
      for each edge vx with x outside T
          if vx is lighter than x.edge
              x.edge <- vx                                    (DECREASEKEY)
  return T
```

## Analysis

The running time depends on the priority queue:

| Priority queue | EXTRACTMIN | DECREASEKEY | Total |
| --- | --- | --- | --- |
| Unsorted array (as in these programs) | $O(V)$ | $O(1)$ | $O(V^2)$ |
| Binary heap | $O(\log V)$ | $O(\log V)$ | $O(E\log V)$ |
| Fibonacci heap | $O(\log V)$ amortized | $O(1)$ amortized | $O(E + V\log V)$ |

The array version is optimal for dense graphs, where $E=\Theta(V^2)$. With a
Fibonacci heap the algorithm runs in linear time whenever
$E = \Omega(V\log V)$.

## Run it

The optional argument is the start vertex. Whatever the start vertex, the
tree's total weight is $14$.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main 0` |
| Java | `java java/Main.java 0` |
| Rust | `rustc -O -o main rust/main.rs && ./main 0` |
| Go | `go run go/main.go 0` |
| Python | `python python/main.py 0` |
| JavaScript | `node javascript/main.js 0` |

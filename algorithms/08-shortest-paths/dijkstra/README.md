# Dijkstra's Algorithm

> Erickson, *Algorithms*, Chapter 8 §8.6 "Best-First: Dijkstra's Algorithm"

## Problem

Find single-source shortest paths in a graph whose edge weights are all
**non-negative**.

## How it works

Use a **priority queue** keyed by $dist$ as the bag: always scan the vertex
with the smallest tentative distance, and relax its outgoing edges.

```text
DIJKSTRA(s):
  INITSSSP(s)
  INSERT(s, 0)
  while the priority queue is not empty
      u <- EXTRACTMIN()
      for each edge u->v
          if u->v is tense
              RELAX(u->v)
              if v is in the priority queue
                  DECREASEKEY(v, dist(v))
              else
                  INSERT(v, dist(v))
```

## Correctness

Let $u_1, u_2, \dots$ be the vertices in the order they are extracted, and
let $d_i$ be $dist(u_i)$ at the moment $u_i$ is extracted. If every edge
weight is non-negative, then

$$
d_1 \le d_2 \le d_3 \le \cdots
$$

Each extracted vertex has its final distance at that moment, so **each vertex
is scanned exactly once**. With negative edges a vertex can be extracted more
than once. The book's version still returns correct distances as long as there
is no negative cycle, but it can take exponential time.

## Analysis

| Priority queue | Time |
| --- | --- |
| Unsorted array (as in these programs) | $O(V^2)$ |
| Binary heap | $O(E\log V)$ |
| Fibonacci heap | $O(E + V\log V)$ |

Dijkstra's algorithm has the same structure as [Jarník's MST
algorithm](../../07-minimum-spanning-trees/jarnik-prim/). The only difference
is the key: the tentative distance $dist(u)+w(u\to v)$ instead of the edge
weight $w(u\to v)$ alone.

## Run it

The program uses the shared 7-vertex sample graph as an undirected graph. It
prints every scan, with the tentative distances it lowered, and then the
resulting shortest-path tree.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main 0` |
| Java | `java java/Main.java 0` |
| Rust | `rustc -O -o main rust/main.rs && ./main 0` |
| Go | `go run go/main.go 0` |
| Python | `python python/main.py 0` |
| JavaScript | `node javascript/main.js 0` |

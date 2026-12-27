# Breadth-First Search: Unweighted Shortest Paths

> Erickson, *Algorithms*, Chapter 8 §8.4 "Breadth-First Search"

## Problem

In a directed graph in which every edge has weight $1$, find the shortest
path, the one with the fewest edges, from a source $s$ to every vertex.

## How it works

Breadth-first search is whatever-first search with a **queue** as the bag. It
is also the generic relaxation algorithm in its simplest form:

```text
BFS(s):
  INITSSSP(s)                  (dist(s) = 0; dist(v) = infinity for every other v)
  PUSH(s)
  while the queue is not empty
      u <- PULL()
      for each edge u->v
          if dist(v) > dist(u) + 1          (u->v is tense)
              dist(v) <- dist(u) + 1;  pred(v) <- u
              PUSH(v)
```

## Correctness

The queue holds vertices in nondecreasing order of distance, and it never
holds more than two distinct distances at once, $d$ and $d+1$. The book
proves this by splitting the run into **phases**: phase $i$ pulls exactly the
vertices at distance $i$ and pushes exactly those at distance $i+1$. So every
vertex is pushed once, with its correct distance, and the predecessor pointers
form a **shortest-path tree**.

## Analysis

| Measure | Bound |
| --- | --- |
| Time | $O(V+E)$ |
| Space | $O(V)$ |

## Run it

The optional argument is the source vertex. Vertex 7 has no incoming edges,
so it is unreachable from every other source.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main 0` |
| Java | `java java/Main.java 0` |
| Rust | `rustc -O -o main rust/main.rs && ./main 0` |
| Go | `go run go/main.go 0` |
| Python | `python python/main.py 0` |
| JavaScript | `node javascript/main.js 0` |

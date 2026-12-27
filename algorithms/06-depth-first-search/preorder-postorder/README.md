# Preorder, Postorder, and Edge Classification

> Erickson, *Algorithms*, Chapter 6 §6.1 "Preorder and Postorder", including "Classifying Vertices and Edges"

## Problem

Run a depth-first search over a whole directed graph, recording *when* each
vertex is first reached and when the search finishes with it. Those times
reveal the structure of the graph, which later sections use for cycle
detection, topological sorting, and strong components.

## How it works

```text
DFSALL(G):                          DFS(v):
  clock <- 0                          mark v
  for all vertices v                  clock <- clock + 1;  v.pre <- clock
      unmark v                        for each edge v->w
  for all vertices v                      if w is unmarked
      if v is unmarked                        w.parent <- v
          DFS(v)                              DFS(w)
                                      clock <- clock + 1;  v.post <- clock
```

Listing the vertices by $v.\mathrm{pre}$ gives the **preorder**; listing them
by $v.\mathrm{post}$ gives the **postorder**. A vertex is *new* before
$v.\mathrm{pre}$, *active* during the interval
$[v.\mathrm{pre}, v.\mathrm{post}]$, and *finished* afterward.

## Parenthesis property

For any two vertices $u$ and $v$, their active intervals are either
**disjoint** or **nested**: one of them is an ancestor of the other in the
depth-first forest. Any other overlap is impossible.

## Edge classification

Classify each edge $u\to v$ by comparing the two intervals:

| Edge type | Interval relationship | Meaning |
| --- | --- | --- |
| Tree | $v.\mathrm{parent} = u$ | `DFS(u)` called `DFS(v)` directly |
| Forward | $u.\mathrm{pre} < v.\mathrm{pre} < v.\mathrm{post} < u.\mathrm{post}$, not a tree edge | $v$ is a proper descendant of $u$ |
| Back | $v.\mathrm{pre} \le u.\mathrm{pre} < u.\mathrm{post} \le v.\mathrm{post}$ | $v$ is an ancestor of $u$, which closes a **cycle** |
| Cross | $v.\mathrm{post} < u.\mathrm{pre}$ | $v$ was finished before $u$ started |

In an *undirected* graph, depth-first search produces only tree edges and
back edges.

**Key lemma.** For every edge $u\to v$,
$u.\mathrm{post} < v.\mathrm{post}$ holds **if and only if** $u\to v$ is a
back edge. [Cycle detection](../cycle-detection/) and
[topological sort](../topological-sort/) both rest on this fact.

## Analysis

| Measure | Bound |
| --- | --- |
| Time | $O(V+E)$ |
| Space | $O(V)$ for the timestamps and the recursion stack |

## Run it

The program runs DFSALL on an 8-vertex directed graph, then prints each
vertex's interval and the class of each of the 12 edges.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main` |
| Java | `java java/Main.java` |
| Rust | `rustc -O -o main rust/main.rs && ./main` |
| Go | `go run go/main.go` |
| Python | `python python/main.py` |
| JavaScript | `node javascript/main.js` |

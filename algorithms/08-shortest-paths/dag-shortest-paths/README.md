# Shortest Paths in a DAG

> Erickson, *Algorithms*, Chapter 8 §8.5 "Directed Acyclic Graphs"

## Problem

Find single-source shortest paths in a **directed acyclic graph** whose edge
weights may be **negative**.

## How it works

In a DAG, shortest-path distances satisfy a simple recurrence over the
*incoming* edges:

$$
dist(v) =
\begin{cases}
0 & v = s\\[2pt]
\displaystyle\min_{u\to v}\big(dist(u) + w(u\to v)\big) & \text{otherwise}
\end{cases}
$$

with $\min\varnothing=\infty$. Evaluate it in **topological order**, which
here is the reverse DFS postorder from [Chapter 6](../../06-depth-first-search/topological-sort/).
Equivalently, push forward: scan the vertices in topological order and
**relax every edge out of each one**:

```text
DAGSSSP(s):
  INITSSSP(s)
  for each vertex u in topological order
      for each edge u->v
          if u->v is tense
              RELAX(u->v)
```

When $u$ is scanned, every edge into $u$ has already been relaxed, so
$dist(u)$ is final. This is just [dynamic programming in a DAG](../../06-depth-first-search/dag-dynamic-programming/).

## Analysis

| Measure | Bound |
| --- | --- |
| Time | $O(V+E)$, including the topological sort |
| Space | $O(V)$ |

Negative edges cause no trouble, because a DAG has no cycles at all, so it
has no negative cycles. Negating every weight gives **longest** paths in
$O(V+E)$ time, which is the basis of critical-path scheduling.

## Run it

In the sample, the negative edges $3\to 4$ (weight $-1$) and $4\to 5$ (weight
$-2$) make the path $0\to1\to3\to4\to5$ the shortest route to vertex 5, with
length $3$. Vertices 6 and 7 come first in topological order, but they are
unreachable from 0.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main 0` |
| Java | `java java/Main.java 0` |
| Rust | `rustc -O -o main rust/main.rs && ./main 0` |
| Go | `go run go/main.go 0` |
| Python | `python python/main.py 0` |
| JavaScript | `node javascript/main.js 0` |

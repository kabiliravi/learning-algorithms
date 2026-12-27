# Dynamic Programming in DAGs

> Erickson, *Algorithms*, Chapter 6 §6.4 "Memoization and Dynamic Programming", including "Dynamic Programming in Dags"

## Problem

You are given a DAG $G$ with edge weights $\ell(u\to v)$ and a target vertex
$t$. Compute the length of the **longest path** from every vertex to $t$, and
the **number of paths** from every vertex to $t$. Both problems are hard in
general graphs (longest path is [NP-hard](../../12-np-hardness/)), but in a
DAG each takes linear time.

## Recurrences

$$
LLP(v) =
\begin{cases}
0 & v = t\\[2pt]
\displaystyle\max_{v\to w}\big(\ell(v\to w) + LLP(w)\big) & \text{otherwise}
\end{cases}
\qquad
\#P(v) =
\begin{cases}
1 & v = t\\[2pt]
\displaystyle\sum_{v\to w}\#P(w) & \text{otherwise}
\end{cases}
$$

with $\max\varnothing = -\infty$: a vertex with no path to $t$ has
$LLP = -\infty$ and $\#P = 0$. Vertex 8 in the sample is such a vertex.

## Memoization in a DAG is depth-first search

A subproblem $LLP(v)$ depends on its successors $w$. Its **dependency graph
is $G$ itself**, so a valid evaluation order is a reverse topological order,
which is exactly **postorder**. Memoized recursion, which recurses on $w$
whenever $LLP(w)$ is not yet known, is literally a depth-first search that
computes $LLP(v)$ at the moment $v$ finishes:

```text
LONGESTPATH(v, t):
  if v = t
      return 0
  if v.LLP is undefined
      v.LLP <- -infinity
      for each edge v->w
          v.LLP <- max{ v.LLP, l(v->w) + LONGESTPATH(w, t) }
  return v.LLP
```

The book's general point: **every dynamic programming algorithm is a
depth-first search, run in postorder, of its own dependency DAG.**
Recording the maximizing successor $w$ also lets you recover the path itself.

## Analysis

| Measure | Bound |
| --- | --- |
| Time | $O(V + E)$ |
| Space | $O(V)$ |

Negate every edge weight and the same algorithm computes *shortest* paths in a
DAG; see [DAG shortest paths](../../08-shortest-paths/dag-shortest-paths/).

## Run it

The optional arguments are the source $s$ and the target $t$. The program
prints $LLP$ and the path count for every vertex, then the longest
$s \leadsto t$ path.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main 0 4` |
| Java | `java java/Main.java 0 4` |
| Rust | `rustc -O -o main rust/main.rs && ./main 0 4` |
| Go | `go run go/main.go 0 4` |
| Python | `python python/main.py 0 4` |
| JavaScript | `node javascript/main.js 0 4` |

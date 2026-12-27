# Dynamic Programming on Trees: Maximum Independent Set

> Erickson, *Algorithms*, Chapter 3 §3.10 "Dynamic Programming on Trees"

## Problem

An **independent set** in a graph is a set of vertices with no edge between
any two of them. Finding the largest independent set in a general graph is
[NP-hard](../../12-np-hardness/). In a **tree**, dynamic programming solves it
in linear time.

## Recurrence

Root the tree at $r$. For each vertex $v$, the largest independent set in the
subtree of $v$ either excludes $v$, so the children are unconstrained, or
includes $v$, so the children are excluded and the grandchildren are
unconstrained. The book writes this as

$$
\operatorname{MIS}(v) = \max\left\{ \sum_{w \downarrow v} \operatorname{MIS}(w),\;\; 1 + \sum_{w\downarrow v}\ \sum_{x \downarrow w} \operatorname{MIS}(x) \right\},
$$

where $w\downarrow v$ means "$w$ is a child of $v$". The cleaner two-function
version, also from the book, is

$$
\begin{aligned}
\operatorname{MISyes}(v) &= 1 + \sum_{w\downarrow v} \operatorname{MISno}(w),\\
\operatorname{MISno}(v) &= \sum_{w\downarrow v} \max\{\operatorname{MISyes}(w),\ \operatorname{MISno}(w)\},
\end{aligned}
$$

and the answer is $\max\{\operatorname{MISyes}(r),\operatorname{MISno}(r)\}$.

## Dynamic program

- **Memoization structure:** store the two values *in the tree nodes
  themselves*, not in a separate array.
- **Order:** a vertex depends only on its children, so evaluate in
  **postorder**. The programs number the vertices so that `parent[v] < v`,
  which means scanning $v$ from $n-1$ down to $0$ is already a valid
  postorder.

**Reconstruction.** Walk top-down. Include $v$ when its parent is not
included and $\operatorname{MISyes}(v) \ge \operatorname{MISno}(v)$.

## Analysis

Each edge is examined a constant number of times:

| Measure | Bound |
| --- | --- |
| Time | $O(n)$ |
| Space | $O(n)$, two numbers per node |

## Run it

The arguments give the parent of each vertex, with `-1` for the root, and
every vertex must come after its parent. For example, `-1 0 0 1 1` is a root
with two children, the first of which has two children of its own.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main -1 0 0 1 1` |
| Java | `java java/Main.java -1 0 0 1 1` |
| Rust | `rustc -O -o main rust/main.rs && ./main -1 0 0 1 1` |
| Go | `go run go/main.go -1 0 0 1 1` |
| Python | `python python/main.py -1 0 0 1 1` |
| JavaScript | `node javascript/main.js -1 0 0 1 1` |

# Topological Sort

> Erickson, *Algorithms*, Chapter 6 §6.3 "Topological Sort", including "Implicit Topological Sort"

## Problem

A **topological ordering** of a directed graph $G$ lists its vertices so that
every edge $u\to v$ goes from an earlier vertex to a later one. A topological
ordering exists **if and only if** $G$ is a DAG. The programs order a small set
of cooking tasks so that every task comes after the tasks it depends on.

## How it works

Run a depth-first search over the whole graph and output the vertices in
**reverse postorder**, from the last vertex to finish to the first:

```text
TOPOLOGICALSORT(G):
  call DFSALL(G), recording the postorder
  return the postorder reversed
```

**Why it works.** In a DAG there are no back edges. By the key lemma of
[preorder and postorder](../preorder-postorder/), every edge $u\to v$ is then
a tree, forward, or cross edge, and each of those satisfies

$$
u.\mathrm{post} > v.\mathrm{post} .
$$

Sorting the vertices by decreasing $\mathrm{post}$ therefore puts every edge
forward. The program checks that property for every edge.

## Implicit topological sort

Many algorithms only need to process the vertices in topological order, or in
reverse topological order. They do not need the explicit list: they can do
the work for each vertex inside the depth-first search, at the moment that
vertex *finishes*. That is exactly reverse topological order. Every dynamic
program on a DAG uses this trick; see
[dynamic programming in DAGs](../dag-dynamic-programming/).

## Analysis

| Measure | Bound |
| --- | --- |
| Time | $O(V+E)$ |
| Space | $O(V)$ |

## Run it

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main` |
| Java | `java java/Main.java` |
| Rust | `rustc -O -o main rust/main.rs && ./main` |
| Go | `go run go/main.go` |
| Python | `python python/main.py` |
| JavaScript | `node javascript/main.js` |

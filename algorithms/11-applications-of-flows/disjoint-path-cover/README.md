# Disjoint Path Covers

> Erickson, *Algorithms*, Chapter 11 §11.5 "Disjoint Path Covers", including "Minimal Faculty Hiring"

## Problem

A **path cover** of a DAG $G$ is a set of vertex-disjoint directed paths that
together contain every vertex. Find a path cover with as **few** paths as
possible. The book's application: the fewest professors needed to teach a
set of courses, where an edge $u\to v$ means one professor can teach $u$ and
then $v$.

## Reduction: bipartite matching

Build a bipartite graph $G'$ with a left copy $v_{out}$ and a right copy
$v_{in}$ of every vertex, and an edge $u_{out}v_{in}$ for every edge
$u\to v$ of $G$. A matching in $G'$ is exactly a set of edges in which every
vertex has at most one chosen successor and at most one chosen predecessor.
In a DAG, such a set is a union of disjoint paths. Each matched edge merges
two paths into one, so

$$
\#\text{paths} = V - |M^*| .
$$

To recover the paths, start at each vertex that has no matched predecessor
and follow the matched successors.

## Analysis

$G'$ has $2V$ vertices and $E$ edges, so the maximum matching takes $O(VE)$
time with Ford-Fulkerson.

In a general directed graph with cycles, the same construction finds a
minimum cover by vertex-disjoint paths *and cycles*. Covering with paths
alone is NP-hard: one path covering everything is a Hamiltonian path.

## Run it

The sample DAG has 8 vertices and a maximum matching of size 6, so 2 paths
suffice: $0\to1\to3\to4\to7$ and $2\to5\to6$.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main` |
| Java | `java java/Main.java` |
| Rust | `rustc -O -o main rust/main.rs && ./main` |
| Go | `go run go/main.go` |
| Python | `python python/main.py` |
| JavaScript | `node javascript/main.js` |

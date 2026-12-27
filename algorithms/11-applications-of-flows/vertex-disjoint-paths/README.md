# Vertex Capacities and Vertex-Disjoint Paths

> Erickson, *Algorithms*, Chapter 11 §11.2 "Vertex Capacities and Vertex-Disjoint Paths"

## Problem

Find the largest set of $s\to t$ paths that share **no vertex** other than
$s$ and $t$. More generally, compute maximum flows when *vertices* have
capacities as well as edges.

## Reduction: vertex splitting

Replace every vertex $v$ by two vertices joined by one edge:

$$
v \;\longmapsto\; v_{in} \xrightarrow{\;c(v)\;} v_{out},
\qquad
u\to v \;\longmapsto\; u_{out}\to v_{in}.
$$

All edges into $v$ now enter $v_{in}$, and all edges out of $v$ leave
$v_{out}$, so every unit of flow through $v$ must cross the edge
$v_{in}\to v_{out}$. For vertex-disjoint paths, set $c(v)=1$ for every
$v\ne s,t$ and $c(e)=1$ for every edge. The new graph has $2V$ vertices and
$E+V$ edges.

The vertex version of Menger's theorem follows: the maximum number of
internally vertex-disjoint $s\to t$ paths equals the minimum number of
vertices whose removal separates $s$ from $t$, provided $s\to t$ is not an
edge.

## Analysis

$$
T = O(VE)\quad\text{(at most } V \text{ augmentations in a graph with } O(V+E) \text{ edges).}
$$

## Run it

The sample graph has $3$ edge-disjoint paths from $0$ to $7$ but only $2$
vertex-disjoint ones: vertex $4$ is a bottleneck, because the paths through
vertices $1$ and $2$ both have to pass through it.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main` |
| Java | `java java/Main.java` |
| Rust | `rustc -O -o main rust/main.rs && ./main` |
| Go | `go run go/main.go` |
| Python | `python python/main.py` |
| JavaScript | `node javascript/main.js` |

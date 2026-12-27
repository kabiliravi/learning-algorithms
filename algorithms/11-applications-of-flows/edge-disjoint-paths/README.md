# Edge-Disjoint Paths

> Erickson, *Algorithms*, Chapter 11 §11.1 "Edge-Disjoint Paths"

## Problem

Given a directed graph $G$ and vertices $s$ and $t$, find the largest set of
$s\to t$ paths that share **no edge**.

## Reduction

Give every edge **capacity $1$** and compute a maximum $(s,t)$-flow $f^*$.

- Every collection of $k$ edge-disjoint paths gives a feasible flow of value
  $k$.
- Conversely, by integrality $f^*$ is a 0/1 flow, and its
  [flow decomposition](../../10-maximum-flows/flow-decomposition/) yields
  $|f^*|$ edge-disjoint paths.

So the maximum number of edge-disjoint paths equals $|f^*|$. Max-flow
min-cut then gives **Menger's theorem**:

$$
\max \#\{\text{edge-disjoint } s\to t \text{ paths}\}
= \min \#\{\text{edges whose removal disconnects } t \text{ from } s\}.
$$

## Analysis

$|f^*| \le \deg^+(s) \le V$, so plain Ford-Fulkerson performs at most $V$
augmentations of $O(E)$ each:

$$
T = O(VE).
$$

## Run it

The program prints the number of paths, then extracts the paths by walking
along saturated edges from $s$.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main` |
| Java | `java java/Main.java` |
| Rust | `rustc -O -o main rust/main.rs && ./main` |
| Go | `go run go/main.go` |
| Python | `python python/main.py` |
| JavaScript | `node javascript/main.js` |

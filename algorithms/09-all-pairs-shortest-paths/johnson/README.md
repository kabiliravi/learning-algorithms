# Johnson's Algorithm

> Erickson, *Algorithms*, Chapter 9 §9.3 "Reweighting" and §9.4 "Johnson's Algorithm"

## Problem

Compute the shortest-path distance $dist(u,v)$ for **every** pair of vertices
in a directed graph whose edges may have negative weights, but which has no
negative cycles.

## Reweighting

Running Dijkstra from every vertex would be fast, but Dijkstra requires
non-negative weights. Choose a **potential** $\pi(v)$ for every vertex and
change each weight to

$$
w'(u\to v) = \pi(u) + w(u\to v) - \pi(v).
$$

Along any path $u = v_0 \to v_1 \to \cdots \to v_k = v$, the sum
**telescopes**:

$$
w'(P) = \pi(u) + w(P) - \pi(v),
$$

so every $u\leadsto v$ path changes length by the same amount, and shortest
paths stay shortest. To make every $w'$ non-negative, add a new vertex $s$
with a 0-weight edge to every vertex, and set $\pi(v) = dist(s, v)$, computed
by [Bellman-Ford](../../08-shortest-paths/bellman-ford/). Every edge in the
shortest-path tree from $s$ satisfies
$dist(s,v) \le dist(s,u) + w(u\to v)$, so

$$
w'(u\to v) = dist(s,u) + w(u\to v) - dist(s,v) \ \ge\ 0 .
$$

## How it works

```text
JOHNSONAPSP(V, E, w):
  add a new vertex s and edges s->v of weight 0 for every v
  pi <- BELLMANFORD(s)                    (or report a negative cycle)
  for every edge u->v
      w'(u->v) <- pi(u) + w(u->v) - pi(v)
  for every vertex u
      run DIJKSTRA(u) with the weights w'
      for every vertex v
          dist(u, v) <- dist'(u, v) - pi(u) + pi(v)
```

## Analysis

$$
\underbrace{O(VE)}_{\text{Bellman-Ford}} + V\cdot\underbrace{O(E + V\log V)}_{\text{Dijkstra, Fibonacci heap}} = O(VE + V^2\log V).
$$

The programs use an array-based Dijkstra, $O(V^2)$ per source and $O(V^3)$
overall, which is fine for a 5-vertex graph. On sparse graphs Johnson beats
Floyd-Warshall's $\Theta(V^3)$.

## Run it

The program prints the potentials $h$, every reweighted edge
(original weight $\Rightarrow$ new weight, all $\ge 0$), and the distance
matrix. The matrix is identical to the ones from
[Floyd-Warshall](../floyd-warshall/) and from
[min-plus squaring](../funny-matrix-multiplication/).

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main` |
| Java | `java java/Main.java` |
| Rust | `rustc -O -o main rust/main.rs && ./main` |
| Go | `go run go/main.go` |
| Python | `python python/main.py` |
| JavaScript | `node javascript/main.js` |

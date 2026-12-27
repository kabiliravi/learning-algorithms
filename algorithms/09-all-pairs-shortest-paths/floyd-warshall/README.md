# The Floyd-Warshall Algorithm

> Erickson, *Algorithms*, Chapter 9 §9.8 "Floyd-Warshall"

## Problem

Compute all-pairs shortest-path distances, and recover the paths themselves,
in a directed graph that may have negative edges. If it has a negative cycle,
detect it.

## Recurrence

Number the vertices $1,\ldots,V$, and let $dist(u,v,r)$ be the length of the
shortest path from $u$ to $v$ whose **intermediate vertices** all lie in
$\{1,\ldots,r\}$. Either the path avoids vertex $r$, or it passes through $r$
exactly once:

$$
dist(u,v,r) =
\begin{cases}
w(u\to v) & r = 0\\[2pt]
\min\big\{\, dist(u,v,r-1),\ \ dist(u,r,r-1) + dist(r,v,r-1) \,\big\} & r > 0
\end{cases}
$$

with $w(u\to u)=0$ and $w(u\to v)=\infty$ when there is no edge.

## How it works

The third index can be dropped and the table updated in place:

```text
FLOYDWARSHALL(V, E, w):
  for all u, v
      dist[u, v] <- w(u->v)
  for r <- 1 to V
      for u <- 1 to V
          for v <- 1 to V
              if dist[u, v] > dist[u, r] + dist[r, v]
                  dist[u, v] <- dist[u, r] + dist[r, v]
```

To recover paths, the programs also store $next[u][v]$, the first hop on a
shortest $u\to v$ path. Whenever the update goes through $r$, set
$next[u][v] \leftarrow next[u][r]$.

There is a **negative cycle** if and only if $dist[v][v] < 0$ for some $v$
once the algorithm finishes.

## Analysis

| Measure | Bound |
| --- | --- |
| Time | $\Theta(V^3)$ |
| Space | $\Theta(V^2)$ |

The constant factors are small and the code is simple. For dense graphs it
is the method of choice; for sparse graphs, [Johnson's
algorithm](../johnson/) is faster.

## Run it

The program prints the distance matrix and two reconstructed paths.
$2\leadsto 0$ uses three negative edges: $2\to3\to1\to4\to0$, of length
$-3-2-4+2=-7$.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main` |
| Java | `java java/Main.java` |
| Rust | `rustc -O -o main rust/main.rs && ./main` |
| Go | `go run go/main.go` |
| Python | `python python/main.py` |
| JavaScript | `node javascript/main.js` |

# The Bellman-Ford Algorithm

> Erickson, *Algorithms*, Chapter 8 §8.7 "Relax ALL the Edges: Bellman-Ford", including "Moore's Improvement" and "Dynamic Programming Formulation"

## Problem

Find single-source shortest paths when edge weights may be **negative**, or
report a **negative cycle** reachable from $s$, in which case some distances
are undefined.

## How it works

Relax **every** tense edge, over and over, in rounds:

```text
BELLMANFORD(s):
  INITSSSP(s)
  repeat V - 1 times
      for every edge u->v
          if u->v is tense
              RELAX(u->v)
  for every edge u->v
      if u->v is tense
          return "Negative cycle!"
```

## Correctness: the dynamic programming view

Let $dist_{\le i}(v)$ be the length of the shortest walk from $s$ to $v$ that
uses **at most $i$ edges**. It satisfies the recurrence

$$
dist_{\le i}(v) = \min\Big\{\, dist_{\le i-1}(v),\ \min_{u\to v}\big(dist_{\le i-1}(u) + w(u\to v)\big) \Big\}.
$$

**Lemma.** After $i$ rounds of relaxation, $dist(v) \le dist_{\le i}(v)$ for
every $v$. If there is no negative cycle, every shortest path is simple and
has at most $V-1$ edges, so $V-1$ rounds suffice. If an edge is **still
tense** after $V-1$ rounds, some reachable cycle has negative length.

To report that cycle, follow predecessor pointers back from the tense edge's
head for $V$ steps. That lands on a cycle of the predecessor graph, and every
such cycle has negative length.

## Moore's improvement

Re-relax an edge only if its tail's distance has changed since the last time:
keep the changed vertices in a **FIFO queue**, so the algorithm becomes
"breadth-first search with relaxation". The worst case stays $O(VE)$, but the
algorithm is often much faster in practice. The programs use the simpler
round-based version and **stop early** in any round that changes nothing.

## Analysis

| Measure | Bound |
| --- | --- |
| Time | $O(VE)$ |
| Space | $O(V)$ |

## Run it

Graph A has negative edges but no negative cycle, so it converges after 2
rounds, and round 3 confirms that nothing is tense. Graph B differs from A in
one weight: $w(4\to3)=1$ instead of $7$. That creates the cycle
$4\to3\to1\to4$ of length $1-2-4=-5$, which the program detects and prints.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main` |
| Java | `java java/Main.java` |
| Rust | `rustc -O -o main rust/main.rs && ./main` |
| Go | `go run go/main.go` |
| Python | `python python/main.py` |
| JavaScript | `node javascript/main.js` |

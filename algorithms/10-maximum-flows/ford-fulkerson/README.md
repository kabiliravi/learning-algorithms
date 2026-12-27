# Ford-Fulkerson and the Maxflow-Mincut Theorem

> Erickson, *Algorithms*, Chapter 10 §10.1 "Flows", §10.2 "Cuts", §10.3 "The Maxflow-Mincut Theorem", and §10.4 "Ford and Fulkerson's Augmenting-Path Algorithm", including "Irrational Capacities"

## Problem

You are given a directed graph $G$ with a source $s$, a target $t$, and edge
capacities $c(e) \ge 0$.

- **Maximum flow:** find a feasible $(s,t)$-flow $f$ of maximum value $|f|$.
- **Minimum cut:** find an $(s,t)$-cut $(S,T)$ of minimum capacity $\|S,T\|$.

## Flows and cuts

A **flow** $f: E\to\mathbb{R}_{\ge 0}$ is **feasible** if it satisfies the
capacity constraints $0\le f(e)\le c(e)$ and the **conservation constraint**
at every vertex other than $s$ and $t$:

$$
\sum_u f(u\to v) = \sum_w f(v\to w).
$$

Its **value** is the net flow out of $s$:

$$
|f| = \sum_w f(s\to w) - \sum_u f(u\to s).
$$

An **$(s,t)$-cut** partitions $V$ into sets $S\ni s$ and $T\ni t$. Its
capacity counts only the edges directed from $S$ to $T$:

$$
\|S,T\| = \sum_{u\in S}\sum_{v\in T} c(u\to v).
$$

**Weak duality.** For every feasible flow $f$ and every $(s,t)$-cut $(S,T)$,

$$
|f| \le \|S,T\|.
$$

## Residual graphs and augmenting paths

The **residual capacity** of a pair $u\to v$ is

$$
c_f(u\to v) =
\begin{cases}
c(u\to v) - f(u\to v) & \text{if } u\to v\in E\\
f(v\to u) & \text{if } v\to u\in E
\end{cases}
$$

An **augmenting path** is any $s\leadsto t$ path in the residual graph $G_f$.
Pushing the bottleneck amount $F=\min_{e\in P} c_f(e)$ along it gives a new
feasible flow $f'$ with $|f'| = |f| + F$.

```text
FORDFULKERSON(G, s, t):
  f <- 0
  while G_f has an s->t path P
      F <- the minimum residual capacity on P
      push F units of flow along P
  return f
```

## The Maxflow-Mincut Theorem

**Theorem (Ford-Fulkerson 1956; Elias-Feinstein-Shannon 1956).** In every
flow network,

$$
\max_f |f| = \min_{(S,T)} \|S,T\|.
$$

*Proof.* When $G_f$ has no augmenting path, let $S$ be the set of vertices
reachable from $s$ in $G_f$. Every edge from $S$ to $T$ is **saturated**, and
every edge from $T$ to $S$ carries **no flow**. So $|f| = \|S,T\|$, and by
weak duality both are optimal. The programs compute this minimum cut exactly
this way.

**Integrality.** If every capacity is an integer, Ford-Fulkerson pushes an
integer amount at each step, so it terminates with an **integer maximum
flow**. Every application in [Chapter 11](../../11-applications-of-flows/)
relies on this fact.

## Analysis

With integer capacities, each augmentation raises $|f|$ by at least $1$ and
costs $O(E)$ time, so the total is

$$
O(E\cdot|f^*|).
$$

That bound is *pseudo-polynomial*: it depends on the numeric value of the
answer, not just the size of the graph. With **irrational** capacities, a bad
choice of augmenting paths may never terminate, and the flow values may converge to
less than the maximum. See [Chapter 10's overview](../README.md).

## Run it

Augmenting paths are found by depth-first search, trying neighbors in
increasing order. Six augmentations reach $|f^*| = 23$, and the program then
prints the minimum cut $S=\{0,1,2,4\}$, whose capacity is $12+7+4 = 23$.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main` |
| Java | `java java/Main.java` |
| Rust | `rustc -O -o main rust/main.rs && ./main` |
| Go | `go run go/main.go` |
| Python | `python python/main.py` |
| JavaScript | `node javascript/main.js` |

# Bipartite Matching

> Erickson, *Algorithms*, Chapter 11 §11.3 "Bipartite Matching"

## Problem

You are given a bipartite graph $G=(L\cup R, E)$, here workers $L$ and the
jobs $R$ they are qualified for. A **matching** is a set of edges no two of
which share a vertex. Find a matching of maximum size.

## Reduction

Direct every edge from $L$ to $R$, add a source $s$ and a target $t$, and
give every edge capacity $1$:

$$
s \xrightarrow{1} \ell \quad(\ell\in L),
\qquad
\ell \xrightarrow{1} r \quad(\ell r\in E),
\qquad
r \xrightarrow{1} t \quad(r\in R).
$$

An integral maximum flow saturates exactly the edges $\ell\to r$ of a maximum
matching, so $|M^*| = |f^*|$.

## Certificates: Hall's theorem

The minimum cut explains *why* the matching cannot be larger. Let $A$ be the
set of workers reachable from $s$ in the final residual graph. Then the jobs
reachable from $s$ are exactly $A$'s neighborhood $N(A)$, and

$$
|A| - |N(A)| = |L| - |M^*| .
$$

This gives **Hall's marriage theorem**: $G$ has a matching that covers $L$
if and only if $|N(A)|\ge|A|$ for every $A\subseteq L$.

## Analysis

$|f^*| \le \min(|L|,|R|) \le V$, so Ford-Fulkerson takes $O(VE)$ time. The
Hopcroft-Karp algorithm improves this to $O(\sqrt V\,E)$.

## Run it

Ana, Ben, and Cai together are qualified only for *cook* and *driver*, so at
most 2 of those 3 workers can be matched. The program finds a maximum
matching of size $3$, and it computes this Hall violation from the minimum
cut.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main` |
| Java | `java java/Main.java` |
| Rust | `rustc -O -o main rust/main.rs && ./main` |
| Go | `go run go/main.go` |
| Python | `python python/main.py` |
| JavaScript | `node javascript/main.js` |

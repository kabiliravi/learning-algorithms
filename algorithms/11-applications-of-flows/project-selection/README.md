# Project Selection

> Erickson, *Algorithms*, Chapter 11 §11.7 "Project Selection"

## Problem

Each project $p$ has a profit $w(p)$, which may be negative, meaning a cost.
Some projects require others: an edge $i\to j$ means "doing $i$ requires
doing $j$". Choose a set $A$ that is **closed** under requirements, meaning
that if $i\in A$ and $i\to j$ then $j\in A$, and that maximizes
$\sum_{p\in A} w(p)$.

## Reduction: minimum cut

$$
s \xrightarrow{\;w(p)\;} p \quad \text{if } w(p) > 0,
\qquad
p \xrightarrow{\;-w(p)\;} t \quad \text{if } w(p) < 0,
\qquad
i \xrightarrow{\;\infty\;} j \quad \text{if } i \text{ requires } j .
$$

Let $(S,T)$ be an $(s,t)$-cut and let $A = S\setminus\{s\}$. The cut has
finite capacity exactly when $A$ is closed, because an infinite edge would
otherwise cross from $S$ to $T$. In that case

$$
\|S,T\| = \underbrace{\sum_{p\notin A,\ w(p)>0} w(p)}_{\text{profit given up}} + \underbrace{\sum_{p\in A,\ w(p)<0} -w(p)}_{\text{costs paid}}
\quad\Longrightarrow\quad
\sum_{p\in A}w(p) = \sum_{w(p)>0}w(p) - \|S,T\| .
$$

So the **minimum cut gives the maximum profit**, and the source side of the
cut is the best set of projects to choose.

## Analysis

One max-flow computation on a network with $n+2$ vertices and
$n + |\text{requirements}|$ edges.

## Run it

Neither *app* ($8-4-3=+1$) nor *website* ($6-3-5=-2$) is the best choice on
its own. Together they share *design*, and adding *api* (which reuses
*database*) brings the profit to $8+6+2-4-3-5=+4$. The pair *ads*/*license*
would lose $1-3=-2$, so the cut leaves it out. The program prints the same
total as $17 - 13$: the positive profits minus the minimum cut.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main` |
| Java | `java java/Main.java` |
| Rust | `rustc -O -o main rust/main.rs && ./main` |
| Go | `go run go/main.go` |
| Python | `python python/main.py` |
| JavaScript | `node javascript/main.js` |

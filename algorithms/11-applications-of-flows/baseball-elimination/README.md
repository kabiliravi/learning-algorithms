# Baseball Elimination

> Erickson, *Algorithms*, Chapter 11 §11.6 "Baseball Elimination"

## Problem

Partway through a season, team $i$ has $W_i$ wins and $R_i$ games left, and
$g_{ij}$ of those games are against team $j$. Can team $x$ still finish in
(at least a tie for) first place?

## Reduction

The best case for $x$ is to win all its remaining games, finishing with
$W_x + R_x$ wins. If some team already has $W_i > W_x + R_x$, then $x$ is
**trivially eliminated**. Otherwise, the question is whether the games among
the other teams can be decided so that no team $i$ ends with more than
$W_x+R_x$ wins:

$$
s \xrightarrow{\;g_{ij}\;} \{i,j\}
\xrightarrow{\;\infty\;} i,\ j,
\qquad
i \xrightarrow{\;W_x + R_x - W_i\;} t .
$$

Team $x$ can still win **if and only if** the maximum flow saturates every
edge out of $s$, that is, if
$|f^*| = \sum_{\{i,j\}\not\ni x} g_{ij}$.

## Certificate

If $x$ is eliminated, the teams $Q$ on the source side of the minimum cut
prove it:

$$
\sum_{i\in Q} W_i + \sum_{\{i,j\}\subseteq Q} g_{ij} \;>\; |Q|\,(W_x + R_x).
$$

The teams in $Q$ win a combined total that exceeds $W_x+R_x$ wins for each of
them, so at least one of them must finish ahead of $x$.

## Analysis

There are $O(V^2)$ game vertices. Each elimination test is one max-flow
computation on a network with $O(V^2)$ vertices and edges.

## Run it

The data is the classic AL East example from the literature. Detroit could
finish with at most $49+27=76$ wins, and no team has more than $76$ yet, so
Detroit is not trivially eliminated. The flow still fails: the other four
teams have $278$ wins plus $27$ games among themselves, and
$305 > 4\times76 = 304$, so one of them must reach at least $77$ wins.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main` |
| Java | `java java/Main.java` |
| Rust | `rustc -O -o main rust/main.rs && ./main` |
| Go | `go run go/main.go` |
| Python | `python python/main.py` |
| JavaScript | `node javascript/main.js` |

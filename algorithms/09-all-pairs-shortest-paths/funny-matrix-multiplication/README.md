# Dynamic Programming and Funny Matrix Multiplication

> Erickson, *Algorithms*, Chapter 9 §9.5 "Dynamic Programming", §9.6 "Divide and Conquer", and §9.7 "Funny Matrix Multiplication"

## Problem

Compute all-pairs shortest-path distances in a graph with no negative cycles.

## Dynamic programming by number of edges (§9.5, Shimbel)

Let $dist_{\le\ell}(u,v)$ be the length of the shortest walk from $u$ to $v$
with **at most $\ell$ edges**. Then

$$
dist_{\le\ell}(u,v) =
\begin{cases}
0 & \ell = 0,\ u = v\\
\infty & \ell = 0,\ u \ne v\\
\displaystyle\min_{x\to v}\big(dist_{\le\ell-1}(u,x) + w(x\to v)\big) \text{ and } dist_{\le\ell-1}(u,v) & \text{otherwise.}
\end{cases}
$$

With no negative cycles, $dist = dist_{\le V-1}$. Evaluating this directly is
"Bellman-Ford from every vertex": $O(V^2E)$ time, which is $O(V^4)$ for dense
graphs.

## Divide and conquer (§9.6)

Any walk with at most $2\ell$ edges splits at its midpoint $x$ into two walks
with at most $\ell$ edges each:

$$
dist_{\le 2\ell}(u,v) = \min_{x}\big(dist_{\le\ell}(u,x) + dist_{\le\ell}(x,v)\big).
$$

So $\lceil\log_2(V-1)\rceil$ **squarings** suffice. Each one costs
$O(V^3)$, for a total of $O(V^3\log V)$.

## Funny matrix multiplication (§9.7)

That recurrence is ordinary matrix multiplication with $(+,\times)$ replaced
by $(\min,+)$:

$$
(A \otimes B)_{uv} = \min_x \big(A_{ux} + B_{xv}\big),
\qquad
D_{2\ell} = D_\ell \otimes D_\ell .
$$

The $(\min,+)$ operations form a **semiring**, so the product is associative,
and squaring works just like fast exponentiation in
[Chapter 1](../../01-recursion/exponentiation/). Strassen-style tricks do not
carry over, though: "min" has no inverse, so the semiring has no subtraction.

## Analysis

| Method | Time |
| --- | --- |
| Shimbel / Bellman-Ford DP, $\ell = 1,2,\ldots,V-1$ | $O(V^4)$ |
| Repeated squaring, $\ell = 1,2,4,\ldots$ | $O(V^3\log V)$ |

## Run it

The program prints $D_1$ (the weight matrix with a zero diagonal), then $D_2$
and $D_4$. Because $4 \ge V-1 = 4$, $D_4$ is the final distance matrix.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main` |
| Java | `java java/Main.java` |
| Rust | `rustc -O -o main rust/main.rs && ./main` |
| Go | `go run go/main.go` |
| Python | `python python/main.py` |
| JavaScript | `node javascript/main.js` |

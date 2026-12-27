# Longest Increasing Subsequence (Dynamic Programming)

> Erickson, *Algorithms*, Chapter 3 §3.6 "Longest Increasing Subsequence": First Recurrence (Is This Next?), Second Recurrence (What's Next?)

## Problem

Find the length of the longest strictly increasing subsequence of $A[1..n]$,
and one subsequence that achieves it. The
[backtracking version](../../02-backtracking/longest-increasing-subsequence/)
takes exponential time.

## First recurrence: "Is this next?"

Add the sentinel $A[0] = -\infty$. $\textsc{LISbigger}(i,j)$ is the length of
the longest increasing subsequence of $A[j..n]$ whose elements all exceed
$A[i]$:

$$
\textsc{LISbigger}(i,j) =
\begin{cases}
0 & j > n\\
\textsc{LISbigger}(i,j+1) & A[i] \ge A[j]\\
\max\{\textsc{LISbigger}(i,j+1),\ 1 + \textsc{LISbigger}(j,j+1)\} & \text{otherwise}
\end{cases}
$$

- **Subproblems:** the pairs $0 \le i < j \le n+1$, of which there are $O(n^2)$.
- **Structure:** a 2D array $LISbigger[0..n][1..n+1]$.
- **Order:** column $j$ depends only on column $j+1$, so fill the columns from
  right to left, in any order within each column.

The time is $O(n^2)$, and so is the space. The space drops to $O(n)$ if you
keep only one column.

## Second recurrence: "What's next?"

$\textsc{LISfirst}(i)$ is the length of the longest increasing subsequence
that starts at $A[i]$:

$$
\textsc{LISfirst}(i) = 1 + \max\big\{\textsc{LISfirst}(j) : j > i,\ A[j] > A[i]\big\},
\qquad \text{answer} = \textsc{LISfirst}(0) - 1 .
$$

This formulation has only $n+1$ subproblems, stored in a 1D array filled from
right to left. Each entry takes $O(n)$ time, so the total is still
$O(n^2)$, but with only $O(n)$ space.

**Reconstruction.** Start at the sentinel, $i = 0$. Repeatedly move to the
first $j > i$ with $A[j] > A[i]$ and
$\textsc{LISfirst}(j) = \textsc{LISfirst}(i) - 1$. The elements visited form
one longest increasing subsequence.

| Recurrence | Subproblems | Time | Space |
| --- | --- | --- | --- |
| LISbigger | $O(n^2)$ | $O(n^2)$ | $O(n^2)$, or $O(n)$ keeping one column |
| LISfirst | $O(n)$ | $O(n^2)$ | $O(n)$ |

(An $O(n\log n)$ algorithm exists that uses binary search over the smallest
possible tail values; the book leaves it as an exercise.)

## Run it

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main 3 1 4 1 5 9 2 6` |
| Java | `java java/Main.java 3 1 4 1 5 9 2 6` |
| Rust | `rustc -O -o main rust/main.rs && ./main 3 1 4 1 5 9 2 6` |
| Go | `go run go/main.go 3 1 4 1 5 9 2 6` |
| Python | `python python/main.py 3 1 4 1 5 9 2 6` |
| JavaScript | `node javascript/main.js 3 1 4 1 5 9 2 6` |

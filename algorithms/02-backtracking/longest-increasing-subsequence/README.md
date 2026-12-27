# Longest Increasing Subsequence (Backtracking)

> Erickson, *Algorithms*, Chapter 2 §2.6 "Longest Increasing Subsequence" and §2.7 "Longest Increasing Subsequence, Take 2"

## Problem

Given a sequence $A[1..n]$, find the length of its longest **increasing
subsequence**: a subsequence $A[i_1] < A[i_2] < \dots < A[i_\ell]$ with
$i_1 < i_2 < \dots < i_\ell$. The elements do not have to be adjacent. For
example, `3 1 4 1 5 9 2 6 5 3 5 8 9 7` has the increasing subsequence
`1 4 5 6 8 9`, of length 6.

## Formulation 1: "Is this next?" (§2.6)

Scan from left to right, and at each element decide whether it is the next
element of the subsequence. To make that decision you need to remember the
last element you took. Let $\textsc{LISbigger}(i, j)$ be the length of the
longest increasing subsequence of $A[j..n]$ whose elements are all larger than
$A[i]$:

$$
\textsc{LISbigger}(i,j) =
\begin{cases}
0 & j > n\\
\textsc{LISbigger}(i, j+1) & A[i] \ge A[j]\\
\max\big\{\textsc{LISbigger}(i,j+1),\ 1 + \textsc{LISbigger}(j, j+1)\big\} & \text{otherwise}
\end{cases}
$$

Add a sentinel $A[0] = -\infty$. The answer is then $\textsc{LISbigger}(0, 1)$.

## Formulation 2: "What's next?" (§2.7)

Instead of a yes/no decision at every element, guess the *index of the next
element* directly. Let $\textsc{LISfirst}(i)$ be the length of the longest
increasing subsequence that *starts* at $A[i]$:

$$
\textsc{LISfirst}(i) = 1 + \max\big\{\textsc{LISfirst}(j) \;:\; j > i \text{ and } A[j] > A[i]\big\},
$$

where $\max\varnothing = 0$. With the sentinel $A[0]=-\infty$, the answer is
$\textsc{LISfirst}(0) - 1$.

## Analysis

Both recursions run in exponential time in the worst case. When the input is
already sorted, the first formulation satisfies $T(n) = 2T(n-1) + O(1)$, so
$T(n) = O(2^n)$. The second explores every increasing subsequence, and a
sorted input has $2^n$ of them. The program's call counts show the blow-up.

The formulations matter for the next chapter. The first has $O(n^2)$ distinct
subproblems $(i,j)$ and the second only $O(n)$, but both lead to
[$O(n^2)$ dynamic programs](../../03-dynamic-programming/longest-increasing-subsequence/).

| Measure | Bound |
| --- | --- |
| Time | $O(2^n)$ |
| Space | $O(n)$ recursion depth |

## Run it

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main 3 1 4 1 5 9 2 6` |
| Java | `java java/Main.java 3 1 4 1 5 9 2 6` |
| Rust | `rustc -O -o main rust/main.rs && ./main 3 1 4 1 5 9 2 6` |
| Go | `go run go/main.go 3 1 4 1 5 9 2 6` |
| Python | `python python/main.py 3 1 4 1 5 9 2 6` |
| JavaScript | `node javascript/main.js 3 1 4 1 5 9 2 6` |

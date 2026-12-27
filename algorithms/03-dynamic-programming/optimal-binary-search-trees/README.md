# Optimal Binary Search Trees (Dynamic Programming)

> Erickson, *Algorithms*, Chapter 3 §3.9 "Optimal Binary Search Trees"

## Problem

Given sorted keys $1..n$ with access frequencies $f[1..n]$, build the binary
search tree with the smallest total cost
$\sum_i f[i]\cdot\operatorname{depth}(i)$, where the root has depth 1. The
[backtracking version](../../02-backtracking/optimal-binary-search-trees/)
takes $\Theta(3^n)$ time.

## Recurrence

Write $F(i,k)$ for the total frequency of keys $i$ through $k$:

$$
F(i,k) = \sum_{j=i}^{k} f[j] .
$$

Then

$$
\textsc{OptCost}(i,k) =
\begin{cases}
0 & i > k\\[2pt]
F(i,k) + \displaystyle\min_{i\le r\le k}\big\{\textsc{OptCost}(i,r-1) + \textsc{OptCost}(r+1,k)\big\} & \text{otherwise.}
\end{cases}
$$

With prefix sums $P[k] = \sum_{j\le k} f[j]$, each $F(i,k) = P[k]-P[i-1]$
takes $O(1)$ time.

## Dynamic program

- **Subproblems:** the intervals $(i,k)$ with $1\le i\le k+1\le n+1$, of which
  there are $O(n^2)$.
- **Structure:** a 2D array $OptCost[1..n+1][0..n]$.
- **Order:** each interval depends only on *shorter* intervals, so fill by
  increasing length $d = k - i$, which is diagonal by diagonal. Filling rows
  bottom-up with each row left to right also works.

```text
OPTIMALBST(f[1..n]):
  compute prefix sums
  for i <- 1 to n+1:  OptCost[i][i-1] <- 0
  for d <- 0 to n-1
      for i <- 1 to n-d
          k <- i + d
          OptCost[i][k] <- infinity
          for r <- i to k
              tmp <- OptCost[i][r-1] + OptCost[r+1][k]
              if tmp < OptCost[i][k]:  OptCost[i][k] <- tmp;  Root[i][k] <- r
          OptCost[i][k] <- OptCost[i][k] + F(i,k)
```

The program prints each optimal tree as `root(left, right)`, with `-` for an
empty subtree.

## Analysis

There are $O(n^2)$ subproblems, and each takes $O(n)$ time to minimize over
roots:

$$
T(n) = \sum_{d=0}^{n-1}\sum_{i=1}^{n-d} (d+1) = \Theta(n^3).
$$

Knuth (1971) showed that you can restrict the search to
$Root[i][k-1] \le r \le Root[i+1][k]$, which brings the time down to
$O(n^2)$.

| Measure | Bound |
| --- | --- |
| Time | $\Theta(n^3)$ |
| Space | $\Theta(n^2)$ |

## Run it

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main 5 2 8 1 4 9 3` |
| Java | `java java/Main.java 5 2 8 1 4 9 3` |
| Rust | `rustc -O -o main rust/main.rs && ./main 5 2 8 1 4 9 3` |
| Go | `go run go/main.go 5 2 8 1 4 9 3` |
| Python | `python python/main.py 5 2 8 1 4 9 3` |
| JavaScript | `node javascript/main.js 5 2 8 1 4 9 3` |

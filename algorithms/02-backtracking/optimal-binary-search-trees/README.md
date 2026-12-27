# Optimal Binary Search Trees (Backtracking)

> Erickson, *Algorithms*, Chapter 2 §2.8 "Optimal Binary Search Trees"

## Problem

You have sorted keys $A[1..n]$ and access frequencies $f[1..n]$: key $i$ will
be searched for $f[i]$ times. Build the binary search tree $T$ that minimizes
the total search cost

$$
\operatorname{Cost}(T, f[1..n]) = \sum_{i=1}^{n} f[i]\cdot \#\text{ancestors of } i \text{ in } T ,
$$

where a node counts as one of its own ancestors, so the root has cost $1$ per
access.

## How it works

Guess which key $r$ is the **root**. Its left subtree is then an optimal tree
for keys $1..r-1$ and its right subtree an optimal tree for keys $r+1..n$.
Every node is one level deeper than it would be in its own subtree, so every
frequency is counted once more:

$$
\operatorname{Cost}(T, f[1..n]) = \sum_{i=1}^{n} f[i] + \operatorname{Cost}(\text{left}, f[1..r-1]) + \operatorname{Cost}(\text{right}, f[r+1..n]).
$$

This gives the recurrence for keys $i..k$:

$$
\textsc{OptCost}(i,k) =
\begin{cases}
0 & i > k\\[2pt]
\displaystyle\sum_{j=i}^{k} f[j] + \min_{i \le r \le k}\Big\{\textsc{OptCost}(i, r-1) + \textsc{OptCost}(r+1, k)\Big\} & \text{otherwise}
\end{cases}
$$

## Analysis

The plain recursion satisfies

$$
T(n) = \sum_{k=1}^{n}\big(T(k-1) + T(n-k)\big) + O(n) = 2\sum_{k=0}^{n-1}T(k) + O(n).
$$

That solves to $T(n) = \Theta(3^n)$. The program counts the calls, and it
makes exactly $3^n$ of them: $3^7 = 2187$ for 7 keys and $3^{10} = 59049$
for 10.
There are only $O(n^2)$ distinct subproblems $(i,k)$, so
[dynamic programming](../../03-dynamic-programming/optimal-binary-search-trees/)
solves the problem in $O(n^3)$ time.

| Measure | Bound |
| --- | --- |
| Time | $\Theta(3^n)$ |
| Space | $O(n)$ recursion depth |

## Run it

The arguments are the frequencies of the keys, in sorted key order.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main 5 2 8 1 4 9 3` |
| Java | `java java/Main.java 5 2 8 1 4 9 3` |
| Rust | `rustc -O -o main rust/main.rs && ./main 5 2 8 1 4 9 3` |
| Go | `go run go/main.go 5 2 8 1 4 9 3` |
| Python | `python python/main.py 5 2 8 1 4 9 3` |
| JavaScript | `node javascript/main.js 5 2 8 1 4 9 3` |

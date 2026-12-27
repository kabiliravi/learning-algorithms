# Subset Sum (Backtracking)

> Erickson, *Algorithms*, Chapter 2 §2.3 "Subset Sum": Correctness, Analysis, Variants

## Problem

Given a set $X$ of positive integers and a target $T$, is there a subset of $X$
whose elements sum to *exactly* $T$? The book's example uses
$X = \{8, 6, 7, 5, 3, 10, 9\}$ and $T = 15$; one answer is $\{8, 7\}$. The
problem is [NP-hard](../../12-np-hardness/), so no polynomial-time algorithm
is known.

## How it works

Look at one element $x$. Either the subset uses $x$, and the rest must sum to
$T - x$, or it does not, and the rest must sum to $T$:

$$
\operatorname{SS}(i, T) =
\begin{cases}
\text{TRUE} & T = 0\\
\text{FALSE} & T < 0 \ \text{or}\ i > n\\
\operatorname{SS}(i+1, T - X[i]) \ \lor\ \operatorname{SS}(i+1, T) & \text{otherwise}
\end{cases}
$$

```text
SUBSETSUM(X, i, T):
  if T = 0               return TRUE
  else if T < 0 or i > n return FALSE
  else
      with <- SUBSETSUM(X, i+1, T - X[i])
      wout <- SUBSETSUM(X, i+1, T)
      return (with OR wout)
```

The programs try the "include" branch first and stop as soon as they find a
subset. They return the subset itself rather than just TRUE, which is the
*construction* variant described in the book.

## Correctness

Induction on $n - i$: every subset of $X[i..n]$ either contains $X[i]$ or does
not, and the recursion explores both possibilities.

## Analysis

$$
T(n) \le 2T(n-1) + O(1) \quad\Rightarrow\quad T(n) = O(2^n).
$$

The recursion tree is the complete binary tree of include/exclude decisions,
pruned whenever $T < 0$. The program's call counts show the difference:
finding $\{8,7\}$ for $T=15$ takes 15 calls, while proving that no subset sums
to $49$ explores the whole tree, $2^8 - 1 = 255$ calls.

The [dynamic-programming version](../../03-dynamic-programming/subset-sum/)
runs in $O(nT)$ time, which is *pseudo-polynomial*: polynomial in the
numeric value of $T$, not in the number of bits needed to write it.

| Measure | Bound |
| --- | --- |
| Time | $O(2^n)$ |
| Space | $O(n)$ recursion depth |

## Run it

The first argument is the target $T$; the rest are the elements of $X$.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main 15 8 6 7 5 3 10 9` |
| Java | `java java/Main.java 15 8 6 7 5 3 10 9` |
| Rust | `rustc -O -o main rust/main.rs && ./main 15 8 6 7 5 3 10 9` |
| Go | `go run go/main.go 15 8 6 7 5 3 10 9` |
| Python | `python python/main.py 15 8 6 7 5 3 10 9` |
| JavaScript | `node javascript/main.js 15 8 6 7 5 3 10 9` |

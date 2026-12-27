# Linear-Time Selection (Median of Medians)

> Erickson, *Algorithms*, Chapter 1 §1.8 "Linear-Time Selection": Quickselect, Good Pivots, Analysis, Sanity Checking

## Problem

Given an unsorted array $A[1..n]$ and a rank $k$, return the $k$-th smallest
element. When $k = \lceil n/2 \rceil$ that element is the **median**. Sorting
answers the question in $O(n\log n)$ time, but you can do it in $O(n)$.

## How it works

**Quickselect** (Hoare) works like [quicksort](../quicksort/) except that it
recurses on only *one* side of the pivot. With a bad pivot that is still
$T(n) = T(n-1) + O(n) = O(n^2)$. The fix, from Blum, Floyd, Pratt, Rivest, and
Tarjan in 1973, is to choose the pivot recursively:

```text
MOMSELECT(A[1..n], k):
  if n <= 25
      return the k-th smallest by brute force
  m <- ceil(n/5)
  for i <- 1 to m
      M[i] <- MEDIANOFFIVE(A[5i-4..5i])
  mom <- MOMSELECT(M[1..m], floor(m/2))     (median of medians)
  r <- PARTITION(A[1..n], mom)
  if k < r       return MOMSELECT(A[1..r-1], k)
  else if k > r  return MOMSELECT(A[r+1..n], k-r)
  else           return mom
```

These implementations partition three ways, into $<$, $=$, and $>$ the pivot,
so duplicate keys are handled correctly.

## Why the pivot is good

Picture the $\lceil n/5\rceil$ blocks as columns of five, sorted vertically,
with the columns ordered by their medians. Half the column medians are at
least $mom$. Each of those columns contributes 3 elements that are also at
least $mom$: its median and the two above it. So at least

$$
3\cdot\left\lceil \tfrac{1}{2}\lceil n/5\rceil \right\rceil \approx \frac{3n}{10}
$$

elements are $\ge mom$, and by the same argument as many are $\le mom$. Either
recursive call therefore sees at most $7n/10$ elements.

## Analysis

$$
T(n) \le T(n/5) + T(7n/10) + O(n).
$$

In the [recursion tree](../recursion-trees/), each level's total work is at
most $\tfrac{1}{5} + \tfrac{7}{10} = \tfrac{9}{10}$ of the level above it. The
level sums therefore *decrease geometrically*:

$$
T(n) \le \sum_{d \ge 0} \left(\tfrac{9}{10}\right)^{d} O(n) = O(n).
$$

**Sanity check.** Blocks of 3 fail: they give
$T(n) = T(n/3) + T(2n/3) + O(n) = O(n\log n)$. Block size 5 is the smallest
that works.

| Measure | Bound |
| --- | --- |
| Time (worst case) | $\Theta(n)$, with a large constant |
| Extra space | $O(n)$ for these copy-based versions; $O(\log n)$ stack if done in place |

## Run it

The first argument is the rank $k$, counting from 1, and the rest are the
numbers. The default run also counts how many recursive calls each selection
makes.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main 3 9 1 8 2 7` |
| Java | `java java/Main.java 3 9 1 8 2 7` |
| Rust | `rustc -O -o main rust/main.rs && ./main 3 9 1 8 2 7` |
| Go | `go run go/main.go 3 9 1 8 2 7` |
| Python | `python python/main.py 3 9 1 8 2 7` |
| JavaScript | `node javascript/main.js 3 9 1 8 2 7` |

# Quicksort

> Erickson, *Algorithms*, Chapter 1 §1.5 "Quicksort"

## Problem

Sort an array $A[1..n]$ in place.

## How it works

Quicksort reverses the roles of mergesort's steps. All the work happens
*before* the recursive calls:

1. **Choose a pivot** element $A[p]$.
2. **Partition:** rearrange the array so everything smaller than the pivot
   comes before it and everything larger comes after it. The pivot ends at its
   final position $r$.
3. **Recurse** on the subarrays to the left and to the right of $r$.

```text
QUICKSORT(A[1..n]):
  if n > 1
      choose a pivot element A[p]
      r <- PARTITION(A, p)
      QUICKSORT(A[1..r-1])
      QUICKSORT(A[r+1..n])

PARTITION(A[1..n], p):
  swap A[p] <-> A[n]
  l <- 0                         (#items < pivot)
  for i <- 1 to n-1
      if A[i] < A[n]
          l <- l+1;  swap A[l] <-> A[i]
  swap A[n] <-> A[l+1]
  return l+1
```

These implementations use the middle element as the pivot. The book's
correctness argument holds for *any* choice of pivot.

## Correctness

PARTITION keeps an invariant: after iteration $i$, the entries $A[1..l]$ are
all less than the pivot and $A[l+1..i]$ are all at least the pivot. Once the
pivot is swapped into slot $l+1$, it is in its sorted position. Strong
induction on $n$ then finishes the proof for QUICKSORT.

## Analysis

If the pivot has rank $r$, then

$$
T(n) = T(r-1) + T(n-r) + O(n).
$$

- **Worst case.** If the pivot is always the minimum or the maximum, then
  $r = 1$ or $r = n$, so $T(n) = T(n-1) + O(n)$ and $T(n) = O(n^2)$.
- **Best case.** If the pivot is always the median, then $T(n) = 2T(n/2) + O(n)$,
  so $T(n) = O(n\log n)$. [Linear-time selection](../linear-time-selection/)
  can find the median in $O(n)$ time, which guarantees this bound, but the
  constant factors are large.
- **Random pivots.** The expected time is $O(n\log n)$, and the high
  probability bound is too.
- **Balanced splits.** Even if every pivot has rank between $n/10$ and
  $9n/10$, then $T(n) \le T(n/10) + T(9n/10) + O(n) = O(n\log n)$.

| Case | Time | Auxiliary space (stack) |
| --- | --- | --- |
| Best | $\Theta(n\log n)$ | $\Theta(\log n)$ |
| Worst | $\Theta(n^2)$ | $\Theta(n)$ |

## Run it

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main 5 2 9 1` |
| Java | `java java/Main.java 5 2 9 1` |
| Rust | `rustc -O -o main rust/main.rs && ./main 5 2 9 1` |
| Go | `go run go/main.go 5 2 9 1` |
| Python | `python python/main.py 5 2 9 1` |
| JavaScript | `node javascript/main.js 5 2 9 1` |

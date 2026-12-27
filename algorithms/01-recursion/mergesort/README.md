# Mergesort

> Erickson, *Algorithms*, Chapter 1 §1.4 "Mergesort"

## Problem

Sort an array $A[1..n]$ of comparable items.

## How it works

Mergesort is the standard example of **divide and conquer**:

1. **Divide** the array into two halves of sizes $\lceil n/2\rceil$ and $\lfloor n/2\rfloor$.
2. **Recurse:** sort each half recursively.
3. **Combine:** *merge* the two sorted halves into one sorted array.

```text
MERGESORT(A[1..n]):
  if n > 1
      m <- floor(n/2)
      MERGESORT(A[1..m])
      MERGESORT(A[m+1..n])
      MERGE(A[1..n], m)

MERGE(A[1..n], m):
  i <- 1; j <- m+1
  for k <- 1 to n
      if j > n               B[k] <- A[i]; i++
      else if i > m          B[k] <- A[j]; j++
      else if A[i] <= A[j]   B[k] <- A[i]; i++
      else                   B[k] <- A[j]; j++
  copy B[1..n] back into A[1..n]
```

Breaking ties with `A[i] <= A[j]` keeps the sort **stable**: equal keys stay in
their original order.

## Correctness

- **MERGE.** By induction on $n-k+1$, the number of items still to be placed:
  $B[k]$ always gets the smallest item that has not been placed yet. That item
  is the head of one of the two sorted halves, and $B[k]$ takes the smaller of
  the two heads.
- **MERGESORT.** By strong induction on $n$. An array of size $0$ or $1$ is
  already sorted. Otherwise the induction hypothesis says both halves come back
  sorted, and MERGE combines them correctly.

## Analysis

MERGE takes $O(n)$ time, so

$$
T(n) = T(\lceil n/2\rceil) + T(\lfloor n/2\rfloor) + O(n).
$$

Ignoring floors and ceilings (§1.7 shows this is safe), $T(n) = 2T(n/2) + O(n)$.
In the [recursion tree](../recursion-trees/), each of the $\log_2 n$ levels
does total work $n$, so

$$
T(n) = \sum_{\ell=0}^{\log_2 n} 2^{\ell}\cdot \frac{n}{2^{\ell}} = O(n\log n).
$$

| Case | Time | Auxiliary space |
| --- | --- | --- |
| Best / average / worst | $\Theta(n\log n)$ | $\Theta(n)$ buffer + $\Theta(\log n)$ stack |

## Run it

Pass integers to sort them. With no arguments, the program sorts the built-in
samples: an empty array, a single element, a reversed array, and duplicates.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main 5 2 9 1` |
| Java | `java java/Main.java 5 2 9 1` |
| Rust | `rustc -O -o main rust/main.rs && ./main 5 2 9 1` |
| Go | `go run go/main.go 5 2 9 1` |
| Python | `python python/main.py 5 2 9 1` |
| JavaScript | `node javascript/main.js 5 2 9 1` |

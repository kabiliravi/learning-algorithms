# Text Segmentation (Interpunctio Verborum Redux)

> Erickson, *Algorithms*, Chapter 3 §3.3 "Interpunctio Verborum Redux"

## Problem

Decide whether a string $A[1..n]$ can be split into dictionary words. Here the
programs also *count* the segmentations and print one of them. The
[backtracking version](../../02-backtracking/text-segmentation/) solves the
same problem in exponential time.

## From recursion to dynamic programming

The backtracking recurrence only ever asks about suffixes $A[i..n]$, so there
are just $n+1$ distinct subproblems:

$$
\textsc{Splittable}(i) =
\begin{cases}
\text{TRUE} & i > n\\[2pt]
\displaystyle\bigvee_{j=i}^{n}\Big(\textsc{IsWord}(i,j) \wedge \textsc{Splittable}(j+1)\Big) & \text{otherwise}
\end{cases}
$$

Turning this into a dynamic program takes three choices:

1. **Subproblems:** $\textsc{Splittable}(i)$ for $1\le i\le n+1$.
2. **Memoization structure:** a one-dimensional array $SplitTable[1..n+1]$.
3. **Evaluation order:** entry $i$ depends on entries $j > i$, so fill the
   array from right to left.

```text
FASTSPLITTABLE(A[1..n]):
  SplitTable[n+1] <- TRUE
  for i <- n down to 1
      SplitTable[i] <- FALSE
      for j <- i to n
          if ISWORD(i, j) and SplitTable[j+1]
              SplitTable[i] <- TRUE
  return SplitTable[1]
```

**Counting** replaces $\bigvee$ with $\sum$, with
$\textsc{Count}(n+1) = 1$ as the base case. The default run includes
`heart` repeated 12 times. That string has $2^{12} = 4096$ segmentations,
because each `heart` can also be read as `he art`. The table finds the count
instantly, while backtracking would have to enumerate all 4096.

**Reconstruction.** Walk forward from $i=1$. Each time, take the shortest
word $A[i..j]$ with $SplitTable[j+1] = \text{TRUE}$, then continue from $j+1$.

## Analysis

| Measure | Bound |
| --- | --- |
| Time | $O(n^2)$ calls to `ISWORD`, $O(n^3)$ if each call compares strings in $O(n)$ |
| Space | $O(n)$ |

## Run it

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main heartsatspin` |
| Java | `java java/Main.java heartsatspin` |
| Rust | `rustc -O -o main rust/main.rs && ./main heartsatspin` |
| Go | `go run go/main.go heartsatspin` |
| Python | `python python/main.py heartsatspin` |
| JavaScript | `node javascript/main.js heartsatspin` |

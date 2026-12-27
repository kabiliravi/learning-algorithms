# N Queens

> Erickson, *Algorithms*, Chapter 2 §2.1 "N Queens"

## Problem

Place $n$ queens on an $n\times n$ chessboard so that no two attack each other:
no two queens may share a row, a column, or a diagonal. Gauss tackled the
$n=8$ case in 1850. The program counts every solution and prints the first one
found.

## How it works

Each row holds exactly one queen, so a solution is an array $Q[1..n]$ where
$Q[i]$ is the column of the queen in row $i$. **Backtracking** builds that
array one row at a time and abandons a partial solution as soon as it breaks a
rule:

```text
PLACEQUEENS(Q[1..n], r):
  if r = n + 1
      print Q[1..n]
  else
      for j <- 1 to n
          legal <- TRUE
          for i <- 1 to r - 1
              if (Q[i] = j) or (Q[i] = j + r - i) or (Q[i] = j - r + i)
                  legal <- FALSE
          if legal
              Q[r] <- j
              PLACEQUEENS(Q[1..n], r + 1)
```

The two diagonal tests use the fact that queens $(i, Q[i])$ and $(r, j)$ share
a diagonal exactly when $|Q[i] - j| = |r - i|$.

The recursive calls form a **recursion tree**, which here is the tree of all
*partial* solutions. Every leaf at depth $n$ is a complete placement.

## Correctness

The invariant is that $Q[1..r-1]$ always holds a legal placement of queens in
the first $r-1$ rows. Every legal extension is tried in row $r$, so every
solution is reached by exactly one root-to-leaf path.

## Analysis

The search tree has at most $\sum_{r}\binom{n}{r} r!$ nodes, far fewer than
$n^n$. Each node does $O(n^2)$ work, which can be cut to $O(n)$ by tracking
which columns and diagonals are taken.

| $n$ | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| solutions | 1 | 0 | 0 | 2 | 10 | 4 | 40 | 92 | 352 | 724 |

Time grows exponentially in $n$. The recursion stack and $Q$ use $O(n)$ space.

## Run it

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main 8` |
| Java | `java java/Main.java 8` |
| Rust | `rustc -O -o main rust/main.rs && ./main 8` |
| Go | `go run go/main.go 8` |
| Python | `python python/main.py 8` |
| JavaScript | `node javascript/main.js 8` |

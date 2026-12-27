# Subset Sum (Dynamic Programming)

> Erickson, *Algorithms*, Chapter 3 §3.8 "Subset Sum"

## Problem

Given positive integers $X[1..n]$ and a target $T$, decide whether some subset
of the $X$'s sums to exactly $T$, and if one does, find it. The
[backtracking version](../../02-backtracking/subset-sum/) takes $O(2^n)$ time.

## Recurrence

$SS(i, t)$ is TRUE exactly when some subset of $X[i..n]$ sums to $t$:

$$
SS(i,t) =
\begin{cases}
\text{TRUE} & t = 0\\
\text{FALSE} & t < 0 \text{ or } i > n\\
SS(i+1, t) \;\lor\; SS(i+1, t - X[i]) & \text{otherwise}
\end{cases}
$$

## Dynamic program

- **Subproblems:** the pairs $(i,t)$ with $1\le i\le n+1$ and $0\le t\le T$,
  of which there are $(n+1)(T+1)$.
- **Structure:** a 2D boolean array.
- **Order:** row $i$ depends only on row $i+1$, so fill the rows from the
  bottom up.

```text
FASTSUBSETSUM(X[1..n], T):
  S[n+1, 0] <- TRUE
  for t <- 1 to T:  S[n+1, t] <- FALSE
  for i <- n down to 1
      S[i, 0] <- TRUE
      for t <- 1 to X[i]-1:  S[i, t] <- S[i+1, t]
      for t <- X[i] to T:    S[i, t] <- S[i+1, t] OR S[i+1, t-X[i]]
  return S[1, T]
```

**Reconstruction.** Walk $i = 1..n$. Take $X[i]$ whenever
$SS(i+1, t - X[i])$ is TRUE, and subtract it from $t$.

## Analysis: pseudo-polynomial time

$$
\text{Time} = \text{Space} = O(nT).
$$

That looks polynomial, but it is not. $T$ is written with only
$\lg T$ bits, so $O(nT)$ is *exponential in the input size*. Such algorithms
are called **pseudo-polynomial**. The algorithm beats backtracking when
$T \ll 2^n$. The run with 40 items and $T = 2023$ fills $41 \times 2024$ table
cells, while backtracking could take up to $2^{40}$ calls.

| Measure | Bound |
| --- | --- |
| Time | $O(nT)$ |
| Space | $O(nT)$; $O(T)$ for a yes/no answer alone, keeping one row |

## Run it

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main 15 8 6 7 5 3 10 9` |
| Java | `java java/Main.java 15 8 6 7 5 3 10 9` |
| Rust | `rustc -O -o main rust/main.rs && ./main 15 8 6 7 5 3 10 9` |
| Go | `go run go/main.go 15 8 6 7 5 3 10 9` |
| Python | `python python/main.py 15 8 6 7 5 3 10 9` |
| JavaScript | `node javascript/main.js 15 8 6 7 5 3 10 9` |

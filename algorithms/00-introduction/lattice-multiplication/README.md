# Lattice Multiplication

> Erickson, *Algorithms*, Chapter 0 §0.2 "Multiplication": Lattice Multiplication

## Problem

You are given two non-negative integers in decimal as digit arrays
$x = x_{m-1}\dots x_1x_0$ and $y = y_{n-1}\dots y_1y_0$. Compute the digits of
their product

$$
x \cdot y = \sum_{i=0}^{m-1}\sum_{j=0}^{n-1} x_i\, y_j\, 10^{i+j}.
$$

This is the grade-school method. The book calls it *lattice multiplication*:
you fill an $m \times n$ grid with the single-digit products $x_i y_j$, then add
the grid along its diagonals.

## How it works

Every digit product $x_i y_j$ has weight $10^{i+j}$, so product $(i,j)$ goes on
diagonal $k = i + j$. Add up each diagonal from the lowest-order one upward,
carrying into the next diagonal as you go:

```text
FIBONACCIMULTIPLY(X[0..m-1], Y[0..n-1]):
  hold <- 0
  for k <- 0 to n+m-1
      for all i and j such that i + j = k
          hold <- hold + X[i] * Y[j]
      Z[k]  <- hold mod 10
      hold  <- floor(hold / 10)
  return Z[0..m+n-1]
```

For example, $934 \times 314$:

| $k$ | diagonal sum $\sum_{i+j=k} x_i y_j$ | hold before | $Z[k]$ | carry |
| --- | --- | --- | --- | --- |
| 0 | $4\cdot4=16$ | 16 | 6 | 1 |
| 1 | $4\cdot1+3\cdot4=16$ | 17 | 7 | 1 |
| 2 | $4\cdot3+3\cdot1+9\cdot4=51$ | 52 | 2 | 5 |
| 3 | $3\cdot3+9\cdot1=18$ | 23 | 3 | 2 |
| 4 | $9\cdot3=27$ | 29 | 9 | 2 |
| 5 | $0$ | 2 | 2 | 0 |

Reading $Z$ from the top gives $293276$.

## Correctness

The invariant: after iteration $k$,

$$
\sum_{t=0}^{k} Z[t]\,10^t + \text{hold}\cdot 10^{k+1} = \sum_{i+j\le k} x_i y_j 10^{i+j}.
$$

Once $k = m+n-1$ the right side is the full product. The carry is then zero,
because $x\cdot y < 10^{m+n}$.

## Complexity

The inner loop does at most $\min(m,n)$ digit multiplications per diagonal, so
the whole algorithm does exactly $mn$ of them:

| Measure | Bound |
| --- | --- |
| Time | $O(mn)$, which is $\Theta(n^2)$ when $m=n$ |
| Space | $O(m+n)$ for the output digits |

You might expect `hold` to grow without bound, but it stays small:
$\text{hold} \le 81\min(m,n) + \text{hold}/10$, so it fits in
$O(\log \min(m,n))$ digits. [Karatsuba](../../01-recursion/karatsuba-multiplication/)
beats the quadratic bound.

## Run it

Each program multiplies the built-in samples. To multiply your own pair, pass
two arguments, for example `934 314`.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main 934 314` |
| Java | `java java/Main.java 934 314` |
| Rust | `rustc -O -o main rust/main.rs && ./main 934 314` |
| Go | `go run go/main.go 934 314` |
| Python | `python python/main.py 934 314` |
| JavaScript | `node javascript/main.js 934 314` |

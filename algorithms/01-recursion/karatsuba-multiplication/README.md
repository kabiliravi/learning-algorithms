# Karatsuba Fast Multiplication

> Erickson, *Algorithms*, Chapter 1 §1.9 "Fast Multiplication"

## Problem

Multiply two $n$-digit numbers $x$ and $y$ in fewer than the $\Theta(n^2)$
digit operations that [lattice multiplication](../../00-introduction/lattice-multiplication/)
needs.

## How it works

Split each number into a high half and a low half of $m = \lfloor n/2\rfloor$
digits:

$$
x = x_1\,10^{m} + x_0, \qquad y = y_1\,10^{m} + y_0 .
$$

Multiplying out gives

$$
xy = x_1y_1\,10^{2m} + (x_1y_0 + x_0y_1)\,10^{m} + x_0y_0 .
$$

That is four half-size products, so $T(n) = 4T(n/2) + O(n) = O(n^2)$, which is
no improvement. **Karatsuba's trick** (1960), which Gauss had already used for
complex numbers, computes the middle term with a *single* extra
multiplication:

$$
x_1y_0 + x_0y_1 = (x_1 + x_0)(y_1 + y_0) - x_1y_1 - x_0y_0 .
$$

```text
FASTMULTIPLY(x, y, n):
  if n = 1
      return x * y
  m <- floor(n/2)
  x1 <- floor(x / 10^m);  x0 <- x mod 10^m
  y1 <- floor(y / 10^m);  y0 <- y mod 10^m
  a <- FASTMULTIPLY(x1, y1, n-m)
  b <- FASTMULTIPLY(x0, y0, m)
  c <- FASTMULTIPLY(x1 + x0, y1 + y0, n-m+1)
  e <- c - a - b
  return a*10^(2m) + e*10^m + b
```

## Analysis

Each call makes three recursive calls on numbers of about half the size, plus
$O(n)$ work for additions and shifts:

$$
T(n) = 3T(n/2) + O(n).
$$

In the [recursion tree](../recursion-trees/), level $d$ has $3^d$ nodes, each
doing $n/2^d$ work, so the level sums $(3/2)^d n$ **increase** geometrically.
The leaves dominate:

$$
T(n) = O\!\left(3^{\log_2 n}\right) = O\!\left(n^{\log_2 3}\right) \approx O(n^{1.58496}).
$$

The program counts single-digit products. When $n = 2^k$ the count grows like
$3^k$, while the schoolbook method needs $n^2 = 4^k$. At $n=256$ the
measured counts are $12{,}827$ for Karatsuba against $65{,}536$ for
schoolbook. The count runs slightly above $3^k$ because a sum such as
$x_1 + x_0$ can carry into an extra digit.

| Measure | Bound |
| --- | --- |
| Time | $O(n^{\log_2 3})$ |
| Space | $O(n)$ per level, $O(n)$ in total, plus $O(\log n)$ stack |

Faster methods exist. Toom-Cook splits into $k$ parts for $O(n^{\log_k(2k-1)})$.
FFT-based algorithms (Schönhage-Strassen) reach $O(n\log n\log\log n)$, and
Harvey and van der Hoeven (2019) reached $O(n\log n)$.

## Run it

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main 1234 5678` |
| Java | `java java/Main.java 1234 5678` |
| Rust | `rustc -O -o main rust/main.rs && ./main 1234 5678` |
| Go | `go run go/main.go 1234 5678` |
| Python | `python python/main.py 1234 5678` |
| JavaScript | `node javascript/main.js 1234 5678` |

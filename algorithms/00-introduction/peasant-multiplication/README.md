# Peasant Multiplication (Duplation and Mediation)

> Erickson, *Algorithms*, Chapter 0 §0.2 "Multiplication": Duplation and Mediation

## Problem

Multiply two non-negative integers $x$ and $y$ using only three operations:
halving (*mediation*), doubling (*duplation*), and addition. Egyptian scribes
used this method, and so did Russian peasants. Inside a computer it is exactly
binary multiplication.

## How it works

The method rests on this recursive identity:

$$
x \cdot y =
\begin{cases}
0 & \text{if } x = 0\\[2pt]
\lfloor x/2 \rfloor \cdot (y + y) & \text{if } x \text{ is even}\\[2pt]
\lfloor x/2 \rfloor \cdot (y + y) + y & \text{if } x \text{ is odd}
\end{cases}
$$

```text
PEASANTMULTIPLY(x, y):
  prod <- 0
  while x > 0
      if x is odd
          prod <- prod + y
      x <- floor(x / 2)
      y <- y + y
  return prod
```

Here is the trace for $123 \times 456$, which the program prints:

| $x$ | $y$ | $x$ odd? | prod |
| --- | --- | --- | --- |
| 123 | 456 | yes | 456 |
| 61 | 912 | yes | 1368 |
| 30 | 1824 | no | 1368 |
| 15 | 3648 | yes | 5016 |
| 7 | 7296 | yes | 12312 |
| 3 | 14592 | yes | 26904 |
| 1 | 29184 | yes | **56088** |

## Correctness

Write the original inputs as $x_0, y_0$. The loop keeps this invariant:

$$
\text{prod} + x\cdot y = x_0 \cdot y_0 .
$$

If $x$ is odd, then $x\cdot y = \lfloor x/2\rfloor(2y) + y$, so moving $y$ into
`prod` keeps the sum the same. If $x$ is even, $x\cdot y = (x/2)(2y)$ exactly.
The loop stops when $x=0$, and the invariant then gives
$\text{prod} = x_0 y_0$.

The odd steps pick out the 1-bits of $x$. Equivalently,

$$
x\cdot y = \sum_{i \,:\, \text{bit } i \text{ of } x = 1} 2^i y .
$$

## Complexity

The loop runs $\lfloor\log_2 x\rfloor + 1$ times. Each iteration adds and
shifts $O(n)$-bit numbers, where $n$ is the number of bits, so the total is

$$
T(n) = O(n) \cdot O(n) = O(n^2) \text{ bit operations.}
$$

That is the same as lattice multiplication.

## Run it

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main 123 456` |
| Java | `java java/Main.java 123 456` |
| Rust | `rustc -O -o main rust/main.rs && ./main 123 456` |
| Go | `go run go/main.go 123 456` |
| Python | `python python/main.py 123 456` |
| JavaScript | `node javascript/main.js 123 456` |

Related: [Lattice multiplication](../lattice-multiplication/) and
[Exponentiation](../../01-recursion/exponentiation/), which applies the same
halving idea to powers.

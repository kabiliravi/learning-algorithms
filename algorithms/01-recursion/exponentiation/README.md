# Exponentiation (Repeated Squaring)

> Erickson, *Algorithms*, Chapter 1 §1.10 "Exponentiation"

## Problem

Given a number $a$ and a positive integer $n$, compute $a^n$ using as few
multiplications as possible. To keep the numbers fixed-size, the programs work
modulo the prime $P = 10^9 + 7$, which is how modular exponentiation is
computed in practice, for example in RSA.

## How it works

The obvious algorithm, `SLOWPOWER`, multiplies $n-1$ times. Two
divide-and-conquer algorithms do far better.

**Pingala's algorithm** (India, before 200 BCE) squares a power of half the
size:

$$
a^n =
\begin{cases}
a & n = 1\\
\left(a^{n/2}\right)^2 & n \text{ even}\\
\left(a^{\lfloor n/2\rfloor}\right)^2 \cdot a & n \text{ odd}
\end{cases}
$$

**Peasant (repeated squaring)** squares the base first, the same way
[peasant multiplication](../../00-introduction/peasant-multiplication/)
doubles $y$:

$$
a^n =
\begin{cases}
a & n = 1\\
\left(a^2\right)^{n/2} & n \text{ even}\\
\left(a^2\right)^{\lfloor n/2\rfloor} \cdot a & n \text{ odd}
\end{cases}
$$

```text
PINGALAPOWER(a, n):              PEASANTPOWER(a, n):
  if n = 1  return a               if n = 1          return a
  x <- PINGALAPOWER(a, floor(n/2)) else if n is even return PEASANTPOWER(a^2, n/2)
  if n is even  return x * x       else              return PEASANTPOWER(a^2, floor(n/2)) * a
  else          return x * x * a
```

## Analysis

Both fast algorithms do one or two multiplications per halving of $n$:

$$
M(n) \le M(\lfloor n/2 \rfloor) + 2 \quad\Rightarrow\quad M(n) = O(\log n).
$$

More precisely, each one uses exactly
$\lfloor\log_2 n\rfloor + \operatorname{popcount}(n) - 1$ multiplications,
where $\operatorname{popcount}(n)$ is the number of 1 bits in $n$. For
example, $3^{13}$ needs $3 + 3 - 1 = 5$ multiplications, against $12$ for
`SLOWPOWER`.

| Algorithm | Multiplications | Stack |
| --- | --- | --- |
| SlowPower | $n - 1$ | $O(1)$ |
| Pingala | $O(\log n)$ | $O(\log n)$ |
| Peasant | $O(\log n)$ | $O(\log n)$, or $O(1)$ if written as a loop |

The default run includes $a^{P-1} \bmod P = 1$, which is Fermat's little
theorem. It takes only 43 multiplications, where `SLOWPOWER` would need
about $10^9$.

## Run it

The arguments are $A$ and $N$, with $N \ge 1$. The program also runs
`SLOWPOWER`, but only when $N \le 10^6$.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main 3 13` |
| Java | `java java/Main.java 3 13` |
| Rust | `rustc -O -o main rust/main.rs && ./main 3 13` |
| Go | `go run go/main.go 3 13` |
| Python | `python python/main.py 3 13` |
| JavaScript | `node javascript/main.js 3 13` |

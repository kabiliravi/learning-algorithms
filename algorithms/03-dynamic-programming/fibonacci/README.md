# Fibonacci Numbers: From Backtracking to Dynamic Programming

> Erickson, *Algorithms*, Chapter 3 §3.1 "Mātrāvṛtta" (Backtracking Can Be Slow; Memo(r)ization: Remember Everything; Dynamic Programming: Fill Deliberately; Don't Remember Everything After All) and §3.2 "Aside: Even Faster Fibonacci Numbers"

## Problem

Compute the Fibonacci number $F_n$, defined by

$$
F_n =
\begin{cases}
n & n < 2\\
F_{n-1} + F_{n-2} & \text{otherwise.}
\end{cases}
$$

Indian prosodists studied these numbers centuries before Fibonacci, as
*mātrāvṛtta*: $F_{n+1}$ counts the poetic meters of total length $n$ made
from short syllables (length 1) and long syllables (length 2).

## Four algorithms

**1. Backtracking can be slow (`RECFIBO`).** Transcribing the recurrence
directly gives a call count of $C(n) = C(n-1) + C(n-2) + 1$, so

$$
C(n) = 2F_{n+1} - 1 = \Theta(\phi^n), \qquad \phi = \frac{1+\sqrt 5}{2} \approx 1.618 .
$$

The program confirms that `RECFIBO(25)` makes $242{,}785$ calls. The same
small subproblems are recomputed again and again.

**2. Memoization, remember everything (`MEMFIBO`).** Store each $F_i$ the first
time you compute it and look it up afterward. That makes $O(n)$ calls.

**3. Dynamic programming, fill deliberately (`ITERFIBO`).** Fill the table
$F[0..n]$ in increasing order, so each entry's dependencies are ready before
it is needed:

```text
ITERFIBO(n):
  F[0] <- 0;  F[1] <- 1
  for i <- 2 to n
      F[i] <- F[i-1] + F[i-2]
  return F[n]
```

**4. Don't remember everything after all (`ITERFIBO2`).** Each step needs only
the two previous values, so $O(1)$ space is enough.

## Even faster: matrix powers (§3.2)

$$
\begin{bmatrix}0 & 1\\ 1 & 1\end{bmatrix}^{n} = \begin{bmatrix}F_{n-1} & F_n\\ F_n & F_{n+1}\end{bmatrix}.
$$

Compute the matrix power by repeated squaring, as in
[exponentiation](../../01-recursion/exponentiation/). That takes only
$O(\log n)$ matrix multiplications: 9 for $n=90$.

*"Whoa! Not so fast!"*: $F_n$ has $\Theta(n)$ bits, so arithmetic on it is not
constant time. With fast multiplication, the matrix method costs
$O(M(n))$ bit operations, where $M(n)$ is the cost of multiplying two $n$-bit
numbers. The iterative method needs $O(n^2)$ bit operations in total.

| Algorithm | Arithmetic operations | Space |
| --- | --- | --- |
| RecFibo | $\Theta(\phi^n)$ | $O(n)$ stack |
| MemFibo | $O(n)$ | $O(n)$ |
| IterFibo | $O(n)$ | $O(n)$ |
| IterFibo2 | $O(n)$ | $O(1)$ |
| Matrix power | $O(\log n)$ | $O(\log n)$ stack |

## Run it

$N$ must satisfy $0 \le N \le 92$, so that $F_N$ fits in a signed 64-bit
integer. The JavaScript version uses `BigInt`.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main 90` |
| Java | `java java/Main.java 90` |
| Rust | `rustc -O -o main rust/main.rs && ./main 90` |
| Go | `go run go/main.go 90` |
| Python | `python python/main.py 90` |
| JavaScript | `node javascript/main.js 90` |

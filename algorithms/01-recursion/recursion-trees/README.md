# Recursion Trees

> Erickson, *Algorithms*, Chapter 1 §1.7 "Recursion Trees", including "Ignoring Floors and Ceilings Is Okay, Honest"

## Problem

Solve divide-and-conquer recurrences of the form

$$
T(n) = r\,T(n/c) + f(n),
$$

which say that an algorithm makes $r$ recursive calls, each on a subproblem of
size $n/c$, and does $f(n)$ extra work outside those calls.

## How it works

Draw the recursion as a tree. The root does $f(n)$ work. Each node at depth
$d$ does $f(n/c^d)$ work, and depth $d$ has $r^d$ nodes. The tree has depth
$L = \log_c n$, so the leaves number

$$
r^{L} = r^{\log_c n} = n^{\log_c r}.
$$

Adding up the levels gives

$$
T(n) = \sum_{d=0}^{L} r^{d} \, f\!\left(\frac{n}{c^{d}}\right).
$$

The sum is often a geometric series, and that leaves three cases:

| Level sums | Dominant term | Result | Example |
| --- | --- | --- | --- |
| **Decreasing** geometrically | root | $T(n) = \Theta(f(n))$ | $T(n)=T(n/2)+n \Rightarrow \Theta(n)$ |
| **Equal** at every level | all $L+1$ levels | $T(n) = \Theta(f(n)\log n)$ | mergesort: $2T(n/2)+n \Rightarrow \Theta(n\log n)$ |
| **Increasing** geometrically | leaves | $T(n) = \Theta(n^{\log_c r})$ | Karatsuba: $3T(n/2)+n \Rightarrow \Theta(n^{\log_2 3})$ |

The program evaluates five recurrences exactly with $T(1)=1$. For $n=16$ it
prints each level's sum, then checks each closed form for every $n = 2^k$ up
to $2^{20}$:

| Recurrence | Exact closed form for $n = 2^k$ |
| --- | --- |
| $2T(n/2)+n$ | $n\log_2 n + n$ |
| $T(n/2)+n$ | $2n - 1$ |
| $2T(n/2)+n^2$ | $2n^2 - n$ |
| $4T(n/2)+n$ | $2n^2 - n$ |
| $3T(n/2)+n$ | $3\cdot 3^{k} - 2n = 3n^{\log_2 3} - 2n$ |

Here is the derivation for $4T(n/2)+n$. Level $d < k$ sums to
$4^d \cdot n/2^d = n\,2^d$, and the leaves contribute $4^k = n^2$. Therefore

$$
T(n) = n\sum_{d=0}^{k-1} 2^d + n^2 = n(n-1) + n^2 = 2n^2 - n .
$$

## Ignoring floors and ceilings

A real recurrence such as $T(n) = 2T(\lceil n/2\rceil) + n$ has the same
asymptotic solution as the clean version. *Domain transformation* shows this.
Define $S(n) = T(n + \alpha)$ and pick the constant $\alpha$ so that $S$
satisfies a clean recurrence. For example, $\alpha = 2$ works for mergesort,
and then $T(n) \le S(n) = O(n\log n)$.

## Run it

The optional argument $K$ sets how far to check the closed forms: every
$n=2^0$ through $n=2^K$.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main 20` |
| Java | `java java/Main.java 20` |
| Rust | `rustc -O -o main rust/main.rs && ./main 20` |
| Go | `go run go/main.go 20` |
| Python | `python python/main.py 20` |
| JavaScript | `node javascript/main.js 20` |

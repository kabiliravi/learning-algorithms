# Storing Files on Tape

> Erickson, *Algorithms*, Chapter 4 §4.1 "Storing Files on Tape"

## Problem

You store $n$ files on a tape, one after another. File $i$ has length $L[i]$.
Reading a file means rewinding to the start of the tape and scanning forward
past every file stored before it. If the files are stored in the order $\pi$,
the cost of reading the $k$-th file is

$$
\operatorname{cost}(\pi(k)) = \sum_{i=1}^{k} L[\pi(i)] .
$$

**Uniform accesses.** Minimize the expected cost
$\frac{1}{n}\sum_{k=1}^{n}\sum_{i=1}^{k}L[\pi(i)]$.

**Weighted accesses.** File $i$ is read $F[i]$ times. Minimize

$$
\Sigma\operatorname{cost}(\pi) = \sum_{k=1}^{n} F[\pi(k)] \sum_{i=1}^{k} L[\pi(i)] .
$$

## Greedy rule

- With uniform accesses, store the files in order of **increasing length**.
- With weighted accesses, store them in order of **increasing ratio**
  $L[i]/F[i]$.

The programs compare $L[i]F[j]$ with $L[j]F[i]$ instead of dividing, so the
comparison stays exact in integer arithmetic.

## Correctness: the exchange argument

Suppose that in the order $\pi$, two *adjacent* files $a = \pi(i)$ and
$b = \pi(i+1)$ satisfy $L[a]/F[a] > L[b]/F[b]$. Swap them. That change
affects only the cost of reading those two files: $b$ gets $L[a]$ cheaper and
$a$ gets $L[b]$ more expensive, so the total cost changes by

$$
\Delta = L[b]\,F[a] - L[a]\,F[b] < 0 .
$$

The swap makes the order strictly cheaper. An optimal order therefore has no
such inversion, which means it is sorted by $L/F$. This **exchange argument**
is the main way to prove that a greedy algorithm is correct.

The program confirms optimality by trying all $n! = 720$ orders of the
sample's 6 files.

## Analysis

| Measure | Bound |
| --- | --- |
| Time | $O(n\log n)$ to sort |
| Space | $O(n)$ |

## Run it

The arguments come in pairs: each file's length followed by its access
frequency. Brute-force verification is limited to $n \le 10$ files.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main 8 9 3 1 5 4` |
| Java | `java java/Main.java 8 9 3 1 5 4` |
| Rust | `rustc -O -o main rust/main.rs && ./main 8 9 3 1 5 4` |
| Go | `go run go/main.go 8 9 3 1 5 4` |
| Python | `python python/main.py 8 9 3 1 5 4` |
| JavaScript | `node javascript/main.js 8 9 3 1 5 4` |

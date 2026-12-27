# Congressional Apportionment (Huntington-Hill)

> Erickson, *Algorithms*, Chapter 0 §0.3 "Congressional Apportionment"

## Problem

You have $n$ states with populations $P_1,\dots,P_n$ and $R \ge n$ seats to
share among them. Give every state at least one seat, and keep the split as
close to proportional as possible. Exact proportionality would give state $s$
its *quota* of seats:

$$
q_s = R \cdot \frac{P_s}{\sum_{t} P_t},
$$

but quotas are usually fractions and seats must be whole, so the quotas have to
be rounded. The U.S. House has used the **Huntington-Hill method** (the "method
of equal proportions") since 1941.

## How it works

The method hands out seats one at a time. A state that already holds $r$ seats
has priority

$$
\operatorname{priority}(s) = \frac{P_s}{\sqrt{r_s\,(r_s+1)}} .
$$

The denominator is the geometric mean of $r$ and $r+1$.

```text
APPORTIONCONGRESS(Pop[1..n], R):
  PQ <- NEWPRIORITYQUEUE
  for s <- 1 to n                         (give every state its first seat)
      Rep[s] <- 1
      INSERT(PQ, s, Pop[s] / sqrt(2))
  for i <- 1 to R - n                     (allocate the remaining seats)
      s <- EXTRACTMAX(PQ)
      Rep[s] <- Rep[s] + 1
      INSERT(PQ, s, Pop[s] / sqrt(Rep[s] * (Rep[s] + 1)))
  return Rep[1..n]
```

For the sample, a 37.25 million state named *Echo* takes the first 7 extra
seats. Its priority starts at $37253956/\sqrt{2}\approx 26342524$, while the
next-highest state, Charlie, starts at $6392017/\sqrt 2 \approx 4519838$. Each
seat Echo wins lowers its priority, and once Echo has 8 seats its priority of
$37253956/\sqrt{72}\approx 4390420$ falls below Charlie's.

## Correctness

The algorithm itself defines the answer, so it is correct by definition. The
book makes a different point: **the output does not depend on how the priority
queue is implemented**. The Census Bureau keeps a sorted column in a
spreadsheet. These programs scan for the maximum, breaking ties toward the
lowest index. A binary heap gives exactly the same output, only faster.

## Complexity

| Priority queue | Time | Space |
| --- | --- | --- |
| Linear scan (used here) | $O(n + nR) = O(nR)$ | $O(n)$ |
| Binary heap | $O(n + R\log n)$ | $O(n)$ |

For the U.S., $n=50$ and $R=435$.

## Run it

The optional argument is the number of seats $R$, which must be at least 6.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c -lm && ./main 30` |
| Java | `java java/Main.java 30` |
| Rust | `rustc -O -o main rust/main.rs && ./main 30` |
| Go | `go run go/main.go 30` |
| Python | `python python/main.py 30` |
| JavaScript | `node javascript/main.js 30` |

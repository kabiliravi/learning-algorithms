# Scheduling Classes (Interval Scheduling)

> Erickson, *Algorithms*, Chapter 4 §4.2 "Scheduling Classes"

## Problem

You have $n$ classes. Class $i$ starts at time $S[i]$ and finishes at time
$F[i]$, and each class occupies the closed interval $[S[i], F[i]]$. Choose
the **largest** set of classes that do not overlap: any two chosen classes
$i$ and $j$ must satisfy $F[i] < S[j]$ or $F[j] < S[i]$.

## Greedy rule

**Take the class that finishes first**, discard every class that conflicts
with it, and repeat.

```text
GREEDYSCHEDULE(S[1..n], F[1..n]):
  sort F and permute S to match
  count <- 1
  X[count] <- 1
  for i <- 2 to n
      if S[i] > F[X[count]]
          count <- count + 1
          X[count] <- i
  return X[1..count]
```

Other natural rules fail: picking the *shortest* class, the class that starts
*earliest*, or the class with the *fewest conflicts* can all produce a
non-optimal schedule.

## Correctness: greedy choice and induction

**Lemma.** At least one maximal conflict-free schedule contains the class
$f$ that finishes first.

**Proof (exchange).** Let $X$ be an optimal schedule, and let $g$ be the
class in $X$ that finishes first. Because $F[f] \le F[g]$, the class $f$
conflicts with nothing in $X \setminus\{g\}$. So $X' = X - g + f$ is also
conflict-free and has the same size. $\square$

After taking $f$, what remains is the same problem on the classes that start
after $F[f]$, so induction finishes the proof. The program also checks every
$2^n$ subset and confirms that the greedy count is the maximum.

## Analysis

| Measure | Bound |
| --- | --- |
| Time | $O(n\log n)$ for the sort, plus $O(n)$ for one scan |
| Space | $O(n)$ |

## Run it

The arguments come in pairs: each class's start time followed by its finish
time. Brute-force verification is limited to $n \le 20$ classes.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main 1 4 3 5 5 7` |
| Java | `java java/Main.java 1 4 3 5 5 7` |
| Rust | `rustc -O -o main rust/main.rs && ./main 1 4 3 5 5 7` |
| Go | `go run go/main.go 1 4 3 5 5 7` |
| Python | `python python/main.py 1 4 3 5 5 7` |
| JavaScript | `node javascript/main.js 1 4 3 5 5 7` |

# Tower of Hanoi

> Erickson, *Algorithms*, Chapter 1 §1.3 "Tower of Hanoi"

## Problem

You have $n$ disks of different sizes stacked on peg A, largest at the bottom.
Move the whole stack to peg C, using peg B as a spare. You may move only one
disk at a time, and you may never put a disk on top of a smaller one.

## How it works: simplify and delegate

The trick is to stop thinking about the small disks. To move the largest disk
$n$, the other $n-1$ disks have to be out of the way, stacked on the spare peg.
So the algorithm has three steps:

1. Recursively move disks $1..n-1$ from the source to the spare peg.
2. Move disk $n$ to the destination.
3. Recursively move disks $1..n-1$ from the spare peg onto the destination.

```text
HANOI(n, src, dst, tmp):
  if n > 0
      HANOI(n-1, src, tmp, dst)
      move disk n from src to dst
      HANOI(n-1, tmp, dst, src)
```

The **recursion fairy** solves the two smaller instances. All you have to check
is that the recursive calls get valid, smaller inputs. Here they do: disk $n$
is larger than every disk they move, so it never blocks them.

## Correctness

The proof is by induction on $n$. The base case $n = 0$ does nothing, which is
correct. For $n > 0$, the induction hypothesis says the two recursive calls are
legal and correct, because disk $n$ sits below everything they touch, and the
single move in between is legal because the destination peg is empty at that
moment.

## Analysis

Let $T(n)$ be the number of moves. Then

$$
T(n) = 2T(n-1) + 1, \qquad T(0) = 0 .
$$

Writing out a few values suggests $T(n) = 2^n - 1$, and induction confirms it:

$$
T(n) = 2(2^{n-1} - 1) + 1 = 2^n - 1 .
$$

This is also optimal. Disk $n$ has to move at least once, and before its first
move all the other disks have to be stacked on one peg, which already takes at
least $T(n-1)$ moves.

| Measure | Bound |
| --- | --- |
| Moves (time) | $\Theta(2^n)$ |
| Recursion depth (stack space) | $\Theta(n)$ |

## Run it

The optional argument is the number of disks. Only the first 32 moves are
printed.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main 4` |
| Java | `java java/Main.java 4` |
| Rust | `rustc -O -o main rust/main.rs && ./main 4` |
| Go | `go run go/main.go 4` |
| Python | `python python/main.py 4` |
| JavaScript | `node javascript/main.js 4` |

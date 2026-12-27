# Text Segmentation (Interpunctio Verborum), Backtracking

> Erickson, *Algorithms*, Chapter 2 §2.5 "Text Segmentation (Interpunctio Verborum)": Index Formulation, Analysis, Variants

## Problem

Ancient Latin was written without spaces between words. Given a string
$A[1..n]$ and a subroutine $\textsc{IsWord}(w)$, decide whether $A$ can be
split into a sequence of words. For example, `BOTHEARTHANDSATURNSPIN` splits as
`BOTH EARTH AND SATURN SPIN`, and also as `BOT HEART HANDS AT URNS PIN`.

## How it works

Guess the **first word**, then let the recursion fairy split the rest. In the
book's *index formulation*, $\textsc{Splittable}(i)$ asks whether the suffix
$A[i..n]$ can be split:

$$
\textsc{Splittable}(i) =
\begin{cases}
\text{TRUE} & i > n\\[2pt]
\displaystyle\bigvee_{j=i}^{n} \Big(\textsc{IsWord}(i, j) \wedge \textsc{Splittable}(j+1)\Big) & \text{otherwise}
\end{cases}
$$

```text
SPLITTABLE(i):
  if i > n
      return TRUE
  for j <- i to n
      if ISWORD(i, j)
          if SPLITTABLE(j + 1)
              return TRUE
  return FALSE
```

The recursive calls only ever need the index $i$ of a suffix, never an
arbitrary substring. That observation is what makes the
[dynamic-programming version](../../03-dynamic-programming/text-segmentation/)
work.

Two variants from the book are implemented here too. The programs return
an actual segmentation, not just TRUE, and they *count* the segmentations by
replacing $\bigvee$ with $\sum$.

## Analysis

In the worst case, where every prefix is a word, the recursion is

$$
T(n) \le \sum_{i=0}^{n-1} T(i) + O(n) \quad\Rightarrow\quad T(n) = O(2^n).
$$

That is exponential, but there are only $n+1$ *distinct* subproblems, which
dynamic programming exploits to solve the problem in $O(n^2)$ time.

## Run it

The default dictionary is `a and art at bot both ear earth hand hands he hear
heart pin sat saturn spin than turn urn urns`. Pass your own text as the
argument.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main heartsatspin` |
| Java | `java java/Main.java heartsatspin` |
| Rust | `rustc -O -o main rust/main.rs && ./main heartsatspin` |
| Go | `go run go/main.go heartsatspin` |
| Python | `python python/main.py heartsatspin` |
| JavaScript | `node javascript/main.js heartsatspin` |

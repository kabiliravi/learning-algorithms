# Huffman Codes

> Erickson, *Algorithms*, Chapter 4 §4.4 "Huffman Codes"

## Problem

You are given an alphabet of characters with frequencies $f[1..n]$. Find a
**prefix-free** binary code, in which no codeword is a prefix of another,
that minimizes the total encoded length

$$
\sum_{i=1}^{n} f[i]\cdot\operatorname{depth}(i).
$$

A prefix-free code is the same thing as a binary tree with the characters at
its leaves: the path from the root spells the codeword, with $0$ for left and
$1$ for right, and the depth of a leaf is the length of its codeword.

## Greedy rule (Huffman, 1951)

**Merge the two least frequent characters** into a new character whose
frequency is their sum, then recurse on the smaller alphabet.

```text
BUILDHUFFMAN(f[1..n]):
  for i <- 1 to n
      L[i] <- 0;  R[i] <- 0
      INSERT(i, f[i])
  for i <- n to 2n-1
      x <- EXTRACTMIN();  y <- EXTRACTMIN()
      f[i] <- f[x] + f[y]
      L[i] <- x;  R[i] <- y
      INSERT(i, f[i])
```

To make every language build the same tree, the programs break frequency ties
by node id. Leaves are numbered in sorted symbol order, and merged nodes
continue the numbering in the order they are created.

## Correctness

1. **Greedy choice.** Some optimal code tree has the two least frequent
   characters $x$ and $y$ as *siblings at maximum depth*. The proof is an
   exchange: swap them with the deepest pair of sibling leaves, and the cost
   does not increase.
2. **Optimal substructure.** Merge $x$ and $y$ into a single character $z$
   with $f[z] = f[x]+f[y]$. Every tree $T'$ for the smaller alphabet gives a
   tree $T$ for the original alphabet by splitting the leaf $z$ back into $x$
   and $y$, and
   $\operatorname{cost}(T) = \operatorname{cost}(T') + f[x] + f[y]$. Optimal
   trees therefore correspond to optimal trees, and induction completes the
   proof.

## Analysis

| Priority queue | Time |
| --- | --- |
| Binary heap | $O(n\log n)$ |
| Linear scan (used here, for simplicity and deterministic ties) | $O(n^2)$ |
| Two queues, if the frequencies are given sorted | $O(n)$ |

For the sample sentence, which has 11 distinct symbols including the space,
the Huffman encoding takes 114 bits. A fixed-length code would need
$\lceil\log_2 11\rceil = 4$ bits per character, or
$4 \times 37 = 148$ bits.

## Run it

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main "abracadabra"` |
| Java | `java java/Main.java "abracadabra"` |
| Rust | `rustc -O -o main rust/main.rs && ./main "abracadabra"` |
| Go | `go run go/main.go "abracadabra"` |
| Python | `python python/main.py "abracadabra"` |
| JavaScript | `node javascript/main.js "abracadabra"` |

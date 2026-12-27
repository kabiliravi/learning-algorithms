# Chapter 0: Introduction

> Erickson, *Algorithms*, Chapter 0

This chapter sets up the vocabulary the rest of the book relies on: what an
algorithm is, how to *describe* one, and how to *analyze* one. Its examples are
old, practical algorithms for multiplying numbers and for apportioning seats.

## Concepts with code

| Concept | Book section | Idea | Time |
| --- | --- | --- | --- |
| [Lattice multiplication](lattice-multiplication/) | §0.2 | Add digit products $x_iy_j$ along the diagonals $i+j=k$ | $O(mn)$ |
| [Peasant multiplication](peasant-multiplication/) | §0.2 | Halve $x$, double $y$, and add $y$ whenever $x$ is odd | $O(n^2)$ |
| [Congressional apportionment](congressional-apportionment/) | §0.3 | Huntington-Hill: give the next seat to the largest $P/\sqrt{r(r+1)}$ | $O(n+R\log n)$ |

## Concepts explained here, without separate code

### What is an algorithm? (§0.1)

An algorithm is an *explicit, precise, unambiguous, mechanically-executable
sequence of elementary instructions*, usually written to accomplish a specific
purpose. The book's first example is the song "$n$ Bottles of Beer on the
Wall". The song is an algorithm because a machine could follow it with no
judgment calls.

### Compass and straightedge (§0.2)

Euclid's geometric constructions are algorithms whose elementary operations are
drawing lines and circles and intersecting them. The book's example multiplies
or divides two lengths by drawing parallel lines through similar triangles.
How fast an algorithm is depends on which operations count as elementary.

### A bad example (§0.4)

An "algorithm" that relies on ambiguous steps, such as "find the best
solution", is not an algorithm at all. A real algorithm cannot leave the hard
part to the reader.

### Describing algorithms (§0.5)

A description has two parts:

1. **Specify the problem** precisely: inputs, outputs, and preconditions.
   Choosing the right abstraction is often most of the work.
2. **Describe the algorithm** clearly enough that a competent programmer can
   implement it. The book prefers structured English and pseudocode to real
   code, and both to vague prose.

### Analyzing algorithms (§0.6)

- **Correctness.** Prove that the algorithm meets its specification, usually by
  induction or with a loop invariant. The [peasant multiplication](peasant-multiplication/)
  page has an example invariant: $\text{prod} + xy = x_0y_0$.
- **Running time.** Count elementary operations as a function of the input
  size $n$, and state the worst-case growth rate in asymptotic notation:

$$
f(n) = O(g(n)) \iff \exists\, c > 0,\ n_0 \text{ such that } f(n) \le c\,g(n)\ \ \forall n \ge n_0 .
$$

  $\Omega$ is the matching lower bound, and $\Theta$ means both bounds hold.

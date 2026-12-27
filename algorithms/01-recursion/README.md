# Chapter 1: Recursion

> Erickson, *Algorithms*, Chapter 1

Recursion is the core design technique of the book. A recursive algorithm
reduces a problem to one or more *smaller instances of the same problem*, and
lets the **recursion fairy** solve those instances.

## Concepts with code

| Concept | Book section | Recurrence | Solution |
| --- | --- | --- | --- |
| [Tower of Hanoi](tower-of-hanoi/) | §1.3 | $T(n)=2T(n-1)+1$ | $2^n-1$ moves |
| [Mergesort](mergesort/) | §1.4 | $T(n)=2T(n/2)+O(n)$ | $O(n\log n)$ |
| [Quicksort](quicksort/) | §1.5 | $T(n)=T(r-1)+T(n-r)+O(n)$ | $O(n^2)$ worst, $O(n\log n)$ with good pivots |
| [Recursion trees](recursion-trees/) | §1.7 | $T(n)=rT(n/c)+f(n)$ | depends on the level sums: decreasing, equal, or increasing |
| [Linear-time selection](linear-time-selection/) | §1.8 | $T(n)\le T(n/5)+T(7n/10)+O(n)$ | $O(n)$ |
| [Karatsuba multiplication](karatsuba-multiplication/) | §1.9 | $T(n)=3T(n/2)+O(n)$ | $O(n^{\log_2 3})$ |
| [Exponentiation](exponentiation/) | §1.10 | $M(n)=M(n/2)+O(1)$ | $O(\log n)$ multiplications |

## Concepts explained here

### Reductions (§1.1)

*Reducing* problem $X$ to problem $Y$ means solving $X$ with an algorithm for
$Y$ as a black box. While designing the algorithm for $X$, you do not care how
the algorithm for $Y$ works. Recursion is the special case $Y = X$, called on a
smaller input. The same idea underlies the
[NP-hardness reductions](../12-np-hardness/) in the last chapter.

### Simplify and delegate (§1.2)

1. If the instance is small or simple enough, **solve it directly** (the base
   case).
2. Otherwise **reduce** it to one or more *simpler* instances of the same
   problem, and hand those to the recursion fairy.

Correctness is proved by **induction**. The induction hypothesis is the
statement that "the recursion fairy solves the smaller instances correctly".

### The divide-and-conquer pattern (§1.6)

1. **Divide** the input into smaller subproblems.
2. **Recurse** on each subproblem.
3. **Combine** the recursive answers into the final answer.

The running time is then usually described by

$$
T(n) = r\,T\!\left(\frac{n}{c}\right) + f(n),
$$

which you can solve with a [recursion tree](recursion-trees/).

# Edit Distance

> Erickson, *Algorithms*, Chapter 3 §3.7 "Edit Distance": Recursive Structure, Recurrence, Dynamic Programming

## Problem

The **edit distance** (Levenshtein distance) between strings $A[1..m]$ and
$B[1..n]$ is the minimum number of single-character insertions, deletions,
and substitutions that turn $A$ into $B$. For example,

$$
\text{FOOD} \to \text{MOOD} \to \text{MOND} \to \text{MONED} \to \text{MONEY},
$$

so $\operatorname{Edit}(\text{FOOD},\text{MONEY}) = 4$.

## Recursive structure

Write an edit sequence as a *gap representation*, an alignment of the two
strings with gaps:

```text
A L G O R - I - T H M
A L - T R U I S T I C
```

Each column holds an insertion (gap on top), a deletion (gap on the bottom),
a substitution (two different letters), or a free match (two equal letters).
Delete the **last column**, and what remains is an optimal alignment of
shorter prefixes. That gives the recurrence

$$
\operatorname{Edit}(i,j) =
\begin{cases}
j & i = 0\\
i & j = 0\\
\min\left\{
\begin{array}{l}
\operatorname{Edit}(i, j-1) + 1 \\
\operatorname{Edit}(i-1, j) + 1 \\
\operatorname{Edit}(i-1, j-1) + \big[A[i] \ne B[j]\big]
\end{array}
\right\} & \text{otherwise}
\end{cases}
$$

where $[\cdot]$ is the Iverson bracket: $1$ if the condition holds, $0$
otherwise.

## Dynamic programming

- **Subproblems:** $(i,j)$ with $0\le i\le m$ and $0\le j\le n$.
- **Structure:** a 2D array $Edit[0..m][0..n]$.
- **Order:** each entry depends on the entries to its left, above it, and
  diagonally up-left, so fill the table row by row.

The program prints the table for FOOD and MONEY. The bottom-right entry is
the answer, $4$.

**Reconstruction.** Walk back from $(m,n)$ to $(0,0)$, at each step moving
to a neighbor that achieved the minimum. These programs prefer the diagonal
move, then deletion, then insertion. That recovers an optimal alignment.

| Measure | Bound |
| --- | --- |
| Time | $\Theta(mn)$ |
| Space | $\Theta(mn)$; $O(\min(m,n))$ for the distance alone, keeping two rows |

Hirschberg's divide-and-conquer method also recovers the alignment in
$O(m+n)$ space.

## Run it

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main FOOD MONEY` |
| Java | `java java/Main.java FOOD MONEY` |
| Rust | `rustc -O -o main rust/main.rs && ./main FOOD MONEY` |
| Go | `go run go/main.go FOOD MONEY` |
| Python | `python python/main.py FOOD MONEY` |
| JavaScript | `node javascript/main.js FOOD MONEY` |

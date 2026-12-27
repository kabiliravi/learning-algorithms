# Graph Coloring (from 3SAT)

> Erickson, *Algorithms*, Chapter 12 §12.10 "Graph Coloring (from 3SAT)"

## Problem

A **proper $k$-coloring** assigns each vertex one of $k$ colors so that
adjacent vertices get different colors. The **chromatic number** $\chi(G)$
is the smallest $k$ that works. **3COLOR** asks whether $\chi(G)\le 3$.
Deciding whether $\chi(G)\le 2$ is easy: that is bipartiteness, testable by
BFS.

## Why 3COLOR is NP-hard

The reduction from 3SAT uses **gadgets**:

- a **truth gadget**, a triangle on vertices labeled $T$, $F$, and $X$,
  which fixes the meaning of three colors;
- a **variable gadget** for each $x_i$, an edge $x_i\,\overline{x_i}$ with
  both endpoints joined to $X$, so exactly one of the two literals gets
  color $T$;
- a **clause gadget** for each clause, a small graph joining its three
  literals to $T$, which is 3-colorable if and only if at least one of the
  three literals is colored $T$.

$\Phi$ is satisfiable if and only if the combined graph is 3-colorable, and
the graph has $O(n+m)$ vertices.

## Backtracking

```text
EXTEND(v):
  if v = n:  return TRUE
  for c in {0, 1, 2}
      if no neighbor of v has color c
          color[v] <- c
          if EXTEND(v + 1):  return TRUE
  uncolor v;  return FALSE
```

In the worst case this takes $O(3^V)$ time, which is no surprise for an
NP-hard problem.

## Run it

| Graph | Result |
| --- | --- |
| Petersen graph | 3-colorable, $\chi = 3$ |
| $K_4$ | not 3-colorable, since it has 4 mutually adjacent vertices |
| wheel $W_5$ | not 3-colorable, because the odd 5-cycle needs 3 colors and the hub needs a 4th |

The counts of recursive calls show the search work. The wheel has no $K_4$
inside it, yet it still needs 4 colors, so a large clique is not the only
thing that forces many colors.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main` |
| Java | `java java/Main.java` |
| Rust | `rustc -O -o main rust/main.rs && ./main` |
| Go | `go run go/main.go` |
| Python | `python python/main.py` |
| JavaScript | `node javascript/main.js` |

# Strong Components: Kosaraju and Sharir's Algorithm

> Erickson, *Algorithms*, Chapter 6 §6.5 "Strong Connectivity" and §6.6 "Strong Components in Linear Time": Kosaraju and Sharir's Algorithm

## Problem

Two vertices $u$ and $v$ of a directed graph are **strongly connected** if
each can reach the other: $u\leadsto v$ and $v\leadsto u$. That relation is an
equivalence, and its classes are the **strong components**. Compute all of
them.

## Strong connectivity (§6.5)

To find the strong component of one vertex $v$, take the vertices reachable
from $v$ in $G$ and intersect them with the vertices reachable from $v$ in the
**reversal** $\operatorname{rev}(G)$, which is $G$ with every edge flipped:

$$
\operatorname{SCC}(v) = \operatorname{reach}_G(v) \cap \operatorname{reach}_{\operatorname{rev}(G)}(v).
$$

That takes $O(V+E)$ time for one vertex, and repeating it for every vertex
would take $O(VE)$. Collapsing each strong component to a single vertex gives
the **strong component graph** $\operatorname{scc}(G)$, which is always a DAG.

## How the linear-time algorithm works

The **last vertex in the postorder** of a depth-first search of
$\operatorname{rev}(G)$ always lies in a **sink** component of $G$, one that
no edge leaves. A search of $G$ from that vertex reaches *exactly* its own
component. Remove the component and repeat:

```text
KOSARAJUSHARIR(G):
  S <- empty stack
  DFSALL on rev(G), pushing each vertex onto S when it finishes   (pass 1)
  while S is not empty                                            (pass 2)
      v <- POP(S)
      if v is unlabeled
          label every unlabeled vertex reachable from v in G with root v
```

Each pass-2 search starts at the unlabeled vertex that finished last in pass
1. Among the remaining components, that vertex always lies in a sink one, so
the search peels off exactly that component. The program therefore lists the
components **sink-first**.

The program also prints the condensation DAG $\operatorname{scc}(G)$, with
components numbered in the order they were found.

## Analysis

Two depth-first searches, plus building the reversed graph:

| Measure | Bound |
| --- | --- |
| Time | $O(V+E)$ |
| Space | $O(V+E)$ for $\operatorname{rev}(G)$ |

[Tarjan's algorithm](../strong-components-tarjan/) finds the same components
in a single depth-first search.

## Run it

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main` |
| Java | `java java/Main.java` |
| Rust | `rustc -O -o main rust/main.rs && ./main` |
| Go | `go run go/main.go` |
| Python | `python python/main.py` |
| JavaScript | `node javascript/main.js` |

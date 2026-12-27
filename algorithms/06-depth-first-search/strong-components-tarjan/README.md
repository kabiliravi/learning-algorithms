# Strong Components: Tarjan's Algorithm

> Erickson, *Algorithms*, Chapter 6 §6.6 "Strong Components in Linear Time": Tarjan's Algorithm

## Problem

Find the strong components of a directed graph with a **single** depth-first
search. [Kosaraju-Sharir](../strong-components-kosaraju-sharir/) needs two
searches and the reversed graph.

## How it works

During the depth-first search, give each vertex $v$ its preorder number
$v.\mathrm{pre}$ and a **low** value: the smallest $\mathrm{pre}$ number that
can be reached from the DFS subtree of $v$ by following tree edges and then
*at most one* other edge into a component that is not yet finished.

$$
v.\mathrm{low} = \min\Big(\{v.\mathrm{pre}\} \;\cup\; \{w.\mathrm{low} : v\to w \text{ a tree edge}\} \;\cup\; \{w.\mathrm{pre} : v\to w,\ w \text{ on the stack}\}\Big)
$$

Then $v$ is the **root** of its strong component, the component's first
vertex in preorder, **if and only if** $v.\mathrm{low} = v.\mathrm{pre}$. The
vertices of that component are exactly the ones above $v$ on an explicit
stack:

```text
TARJANDFS(v):
  clock <- clock + 1
  v.pre <- clock;  v.low <- v.pre
  PUSH(S, v)
  for each edge v->w
      if w.pre is undefined
          TARJANDFS(w)
          v.low <- min(v.low, w.low)
      else if w is on S
          v.low <- min(v.low, w.pre)
  if v.low = v.pre
      repeat
          w <- POP(S)
          label w as part of v's component
      until w = v
```

A component is finished as soon as its root finishes, and every component it
can reach has already been finished. So Tarjan's algorithm also emits the
components **sink-first**, which is a reverse topological order of
$\operatorname{scc}(G)$.

## Analysis

A single DFS does $O(1)$ extra work per edge:

| Measure | Bound |
| --- | --- |
| Time | $O(V+E)$ |
| Space | $O(V)$ |

## Run it

The program uses the same graph as Kosaraju-Sharir and prints the
$\mathrm{pre}$ and $\mathrm{low}$ value of every vertex.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main` |
| Java | `java java/Main.java` |
| Rust | `rustc -O -o main rust/main.rs && ./main` |
| Go | `go run go/main.go` |
| Python | `python python/main.py` |
| JavaScript | `node javascript/main.js` |

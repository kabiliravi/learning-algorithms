# Flood Fill (a Graph Reduction)

> Erickson, *Algorithms*, Chapter 5 §5.7 "Graph Reductions: Flood Fill"

## Problem

You are given an $n\times n$ image of colored pixels and one pixel $p$. Recolor
the whole **region** containing $p$, meaning the maximal set of same-colored
pixels connected through horizontal and vertical neighbors. This is the
paint-bucket tool in an image editor.

## The reduction

You do not need a new algorithm. You need to **recognize** that the image is a
graph:

- **Vertices:** pixels. There are $V = n^2$ of them.
- **Edges:** pairs of horizontally or vertically adjacent pixels *of the same
  color*. There are at most $E \le 2n(n-1)$ of them.

A region is then exactly a connected component, so flood fill is a
[whatever-first search](../whatever-first-search/) from $p$ that recolors
each vertex it reaches. You never have to *build* the graph. Compute the
neighbors of a pixel on the fly as the four grid cells around it, an
**implicit graph**.

```text
FLOODFILL(image, p, new):
  old <- color(p)
  push p onto the stack
  while the stack is not empty
      pop q
      if q is inside the image and color(q) = old
          color(q) <- new
          push the 4 neighbors of q
```

## Analysis

$$
O(V + E) = O(n^2 + 2n(n-1)) = O(n^2),
$$

which is linear in the number of pixels. More precisely, the work is linear
in the size of the filled region, plus its border.

| Measure | Bound |
| --- | --- |
| Time | $O(\text{region size})$, at most $O(n^2)$ |
| Space | $O(\text{region size})$ for the stack |

**The lesson** of this section is to reduce new problems to standard graph
problems. Describe the graph precisely, including its vertices, edges,
direction, and weights, then call a known algorithm on it as a black box.

## Run it

With no arguments, the program performs three fills on a 6×10 sample image.
With `ROW COL`, it fills that pixel's region with `*`.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main 1 2` |
| Java | `java java/Main.java 1 2` |
| Rust | `rustc -O -o main rust/main.rs && ./main 1 2` |
| Go | `go run go/main.go 1 2` |
| Python | `python python/main.py 1 2` |
| JavaScript | `node javascript/main.js 1 2` |

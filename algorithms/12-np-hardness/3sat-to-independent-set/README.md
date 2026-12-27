# Maximum Independent Set (from 3SAT)

> Erickson, *Algorithms*, Chapter 12 §12.7 "Maximum Independent Set (from 3SAT)"

## Problem

An **independent set** in an undirected graph $G$ is a set of vertices with
no edges between them. MaxIndSet asks for the size of the largest one; the
decision version asks whether $G$ has one of size $\ge k$.

## The reduction

Given a 3CNF formula $\Phi$ with $k$ clauses, build a graph $G_\Phi$:

- one vertex for each **literal occurrence**, giving $3k$ vertices;
- an edge between every two literals in the **same clause**, giving one
  triangle per clause;
- an edge between every pair of **contradictory** literals $x$ and
  $\overline x$.

**Claim.** $\Phi$ is satisfiable $\iff$ $G_\Phi$ has an independent set of
size $k$.

- ($\Rightarrow$) Take a satisfying assignment and pick one true literal from
  each clause. The picks lie in different triangles, and no two of them
  contradict each other.
- ($\Leftarrow$) An independent set of size $k$ takes exactly one vertex from
  each triangle, and never both $x$ and $\overline x$. Set the chosen
  literals true and every other variable arbitrarily. Every clause then
  contains a true literal.

The reduction takes polynomial time, $O(k^2)$, so MaxIndSet is NP-hard.

## Run it

The program builds $G_\Phi$, which has $12$ vertices and $20$ edges for 4
clauses. It finds a maximum independent set by brute force over $2^{12}$
subsets, then turns the set back into an assignment and checks that the
assignment satisfies $\Phi$.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main` |
| Java | `java java/Main.java` |
| Rust | `rustc -O -o main rust/main.rs && ./main` |
| Go | `go run go/main.go` |
| Python | `python python/main.py` |
| JavaScript | `node javascript/main.js` |

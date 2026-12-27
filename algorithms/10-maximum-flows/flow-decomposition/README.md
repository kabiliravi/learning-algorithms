# Flow Decomposition

> Erickson, *Algorithms*, Chapter 10 §10.5 "Combining and Decomposing Flows"

## Problem

Write a given feasible $(s,t)$-flow as a weighted sum of simple flows along
**paths** from $s$ to $t$ and around **directed cycles**.

## Theorem

Every feasible $(s,t)$-flow $f$ can be written as a weighted sum of directed
$(s,t)$-paths and directed cycles,

$$
f = \sum_{P} \alpha_P\,\mathbb{1}_P + \sum_{C} \beta_C\,\mathbb{1}_C,
\qquad \alpha_P, \beta_C > 0 ,
$$

using **at most $E$ terms** in total. The value of the flow comes from the
paths alone: $|f| = \sum_P \alpha_P$. If $f$ is an integer flow, every weight
can be chosen to be an integer.

## How it works

```text
DECOMPOSE(f):
  while some edge carries flow
      walk from s along edges that carry flow (or from any vertex with outflow,
      once s has none left)
      if the walk reaches t: it is a path P
      if it repeats a vertex: the repeated part is a cycle C
      w <- the smallest flow on P or C
      record (P or C, w) and subtract w from every edge on it
```

Conservation guarantees the walk can always continue, and each subtraction
reduces at least one edge's flow to $0$. That gives the bound of $E$ pieces,
and with a careful implementation $O(VE)$ time.

## Run it

The sample flow has value $8$ and contains the circulation
$2\to4\to3\to2$. The program extracts that cycle first, carrying $2$ units,
then four paths, carrying $1+4+1+2 = 8 = |f|$.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main` |
| Java | `java java/Main.java` |
| Rust | `rustc -O -o main rust/main.rs && ./main` |
| Go | `go run go/main.go` |
| Python | `python python/main.py` |
| JavaScript | `node javascript/main.js` |

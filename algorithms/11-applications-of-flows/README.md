# Chapter 11: Applications of Flows and Cuts

> Erickson, *Algorithms*, Chapter 11

The maxflow-mincut theorem, together with **integrality** (integer
capacities give an integer maximum flow), turns many combinatorial problems
into a single max-flow computation. In every reduction you **build a
network**, **compute a maximum flow or minimum cut**, and **translate** the
result back into the original problem. That third step needs a proof in
both directions. Each program here carries its own small Edmonds-Karp routine
on an adjacency matrix.

## Concepts with code

| Concept | Book section | Network | Answer |
| --- | --- | --- | --- |
| [Edge-disjoint paths](edge-disjoint-paths/) | §11.1 | unit edge capacities | $\lvert f^*\rvert$ paths (Menger) |
| [Vertex-disjoint paths](vertex-disjoint-paths/) | §11.2 | split $v$ into $v_{in}\to v_{out}$ | $\lvert f^*\rvert$ paths |
| [Bipartite matching](bipartite-matching/) | §11.3 | $s\to L\to R\to t$, all capacities $1$ | $\lvert M^*\rvert=\lvert f^*\rvert$; Hall certificate |
| [Tuple selection: exam scheduling](tuple-selection/) | §11.4 | one layer per tuple coordinate | scheduled exams $=\lvert f^*\rvert$ |
| [Disjoint path covers](disjoint-path-cover/) | §11.5 | bipartite $v_{out}$, $v_{in}$ | $V-\lvert M^*\rvert$ paths |
| [Baseball elimination](baseball-elimination/) | §11.6 | games $\to$ teams $\to t$ | eliminated $\iff$ not all games fit |
| [Project selection](project-selection/) | §11.7 | profits from $s$, costs to $t$, $\infty$ requirements | $\sum_{w>0} w - \min\text{cut}$ |

## Concepts explained here

### The general pattern

1. Each unit of flow represents one **choice**: a path, a matched pair, a
   scheduled exam.
2. Each **capacity** represents a constraint, such as "each worker at most
   once" or "each room once per slot".
3. **Infinite** capacities forbid certain cuts, so that a finite cut encodes
   a feasible set, as in project selection.
4. Integrality ensures that the max flow can be decomposed into integral
   choices.

### Minimum cuts as certificates

A maximum flow shows that a solution of a certain size exists, and a minimum
cut of the same value shows that nothing better is possible. Hall's theorem,
Menger's theorem, König's theorem, and the baseball-elimination certificate
are all instances of max-flow min-cut duality.

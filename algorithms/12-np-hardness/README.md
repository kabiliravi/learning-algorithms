# Chapter 12: NP-Hardness

> Erickson, *Algorithms*, Chapter 12

Every earlier chapter gave fast algorithms. This one explains why, for many
natural problems, nobody expects to find one, and how to **prove** that a new
problem is at least as hard as those.

## Concepts with code

| Concept | Book section | What the program does |
| --- | --- | --- |
| [SAT and brute force](sat/) | §12.5 and §12.6 | tries all $2^n$ assignments of a CNF formula; CircuitSAT $\to$ SAT $\to$ 3SAT |
| [3SAT $\to$ Maximum Independent Set](3sat-to-independent-set/) | §12.7 | builds the triangle-and-conflict graph and maps the solution back |
| [Clique and Vertex Cover](clique-vertex-cover/) | §12.9 | $\alpha(G)=\omega(\overline G)$ and $\tau(G)=V-\alpha(G)$, checked by brute force |
| [Graph coloring](graph-coloring/) | §12.10 | backtracking 3-coloring; the 3SAT gadget reduction |
| [Hamiltonian cycle](hamiltonian-cycle/) | §12.11 | backtracking; the Petersen graph is not Hamiltonian |

## Concepts explained here

### A game you can't win (§12.1)

Suppose your boss asks for an efficient algorithm that nobody can find.
Instead of admitting defeat, prove that the problem is as hard as a large
class of problems that thousands of researchers have failed to solve
efficiently. That is a proof of **NP-hardness**.

### P versus NP (§12.2)

| Class | Definition |
| --- | --- |
| $\mathsf P$ | decision problems solvable in polynomial time |
| $\mathsf{NP}$ | decision problems where every *yes* instance has a polynomial-size **certificate** checkable in polynomial time |
| $\mathsf{co\text{-}NP}$ | the *no* instances have such certificates |

$\mathsf P\subseteq\mathsf{NP}$, and whether $\mathsf P=\mathsf{NP}$ is the
most famous open problem in computer science. Almost everyone believes that
$\mathsf P\ne\mathsf{NP}$. "NP" stands for *nondeterministic polynomial
time*, not for "non-polynomial".

### NP-hard, NP-easy, and NP-complete (§12.3)

| Term | Meaning |
| --- | --- |
| **NP-hard** | a polynomial-time algorithm for it would give one for **every** problem in $\mathsf{NP}$ |
| **NP-easy** | solvable in polynomial time given an oracle for some problem in $\mathsf{NP}$ |
| **NP-complete** | both NP-hard and in $\mathsf{NP}$ |

If any single NP-hard problem were in $\mathsf P$, then $\mathsf P=\mathsf{NP}$.

### Formal definitions (§12.4)

Formally, a *problem* is a **language** $L\subseteq\Sigma^*$, the set of
strings that encode *yes* instances. A **Karp reduction** (polynomial-time
many-one reduction) $L_1\le_P L_2$ is a function $f$, computable in
polynomial time, with

$$
x\in L_1 \iff f(x)\in L_2 .
$$

Cook's original definition allows more general *Turing reductions*: a
polynomial-time algorithm that may call a subroutine for $L_2$ many times.

### Reductions and the general pattern (§12.5 and §12.8)

To prove that problem $X$ is NP-hard, **reduce a known NP-hard problem $Y$
to $X$**. Do not reduce in the other direction.

1. Describe a polynomial-time transformation $f$ from instances of $Y$ to
   instances of $X$.
2. Prove that if $y$ is a *yes* instance of $Y$, then $f(y)$ is a *yes*
   instance of $X$.
3. Prove that if $f(y)$ is a *yes* instance of $X$, then $y$ is a *yes*
   instance of $Y$. This direction is usually harder, and it is the one
   people forget.
4. Argue that $f$ runs in polynomial time.

Most reductions use **gadgets**: small subgraphs that simulate the
variables and clauses of the source problem.

```text
CircuitSAT → SAT → 3SAT → MaxIndSet → MaxClique, MinVertexCover
                    3SAT → 3Color
                    3SAT / VertexCover → HamiltonianCycle → TSP, HamPath
                    VertexCover → SubsetSum → Partition, Knapsack
```

### Subset Sum (from Vertex Cover) (§12.12)

Encode each vertex and each edge as a big number written in base 4, with one
digit per edge plus a leading digit that counts the cover size. A subset
reaching the target exists exactly when $G$ has a vertex cover of size $k$.
The numbers have $\Theta(E)$ digits, so they are **exponentially large**.
That is why the
$O(nT)$ dynamic program from [Chapter 3](../03-dynamic-programming/subset-sum/)
does not contradict NP-hardness: it is only *pseudo-polynomial*, since $T$
can be exponential in the input size. Subset Sum is **weakly NP-hard**.

### Other useful NP-hard problems (§12.13)

Planar 3SAT, Not-All-Equal 3SAT, 1-in-3 SAT, MaxCut, 3-dimensional matching,
partition, 3-partition (strongly NP-hard), bin packing, set cover, Steiner
tree, minimum-degree spanning tree, longest path, and many more. Choose as
the source of a reduction the one that most resembles your problem.

### Choosing the right problem (§12.14)

Reducing from the right problem makes the proof easier.

| If your problem involves | Reduce from |
| --- | --- |
| choosing a subset with pairwise constraints | independent set or vertex cover |
| assigning labels with local constraints | 3-coloring |
| ordering or routing through everything | Hamiltonian cycle or path |
| numbers | subset sum, partition, 3-partition |
| everything else | 3SAT, the universal starting point |

### A frivolous real-world example (§12.15)

The book shows that generalized *Super Mario Brothers*, played on an
arbitrary level, is NP-hard. Level elements act as gadgets for variables,
clauses, and crossovers, giving a reduction from 3SAT.

### On beyond zebra (§12.16)

$$
\mathsf P \subseteq \mathsf{NP} \subseteq \mathsf{PSPACE} \subseteq \mathsf{EXP} \subsetneq \cdots
$$

- **PSPACE**: problems solvable in polynomial *space*. PSPACE-complete
  problems include deciding quantified boolean formulas (QBF) and the winner
  of many generalized games, such as generalized Geography.
- **EXP**: problems solvable in exponential time. Generalized chess and Go
  with the Japanese ko rule are EXP-complete, and $\mathsf P\ne\mathsf{EXP}$
  is a *theorem*, proved by the time hierarchy theorem.
- **Undecidable** problems, such as the halting problem, cannot be solved by
  any algorithm at all.

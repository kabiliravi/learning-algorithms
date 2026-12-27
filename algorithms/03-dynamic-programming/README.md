# Chapter 3: Dynamic Programming

> Erickson, *Algorithms*, Chapter 3

Dynamic programming is **recursion without repetition**. Start from a
[backtracking](../02-backtracking/) recurrence, notice that it solves the same
subproblems over and over, and store each answer the first time you compute
it, either by memoization or by filling a table in a deliberate order.

## Concepts with code

| Concept | Book section | Subproblems | Time |
| --- | --- | --- | --- |
| [Fibonacci numbers](fibonacci/) | §3.1 and §3.2 | $F(i)$, $0\le i\le n$ | $O(n)$, or $O(\log n)$ by matrix powers |
| [Text segmentation](text-segmentation/) | §3.3 | suffixes $i$ | $O(n^2)$ |
| [Longest increasing subsequence](longest-increasing-subsequence/) | §3.6 | pairs $(i,j)$, or single indices $i$ | $O(n^2)$ |
| [Edit distance](edit-distance/) | §3.7 | prefix pairs $(i,j)$ | $O(mn)$ |
| [Subset sum](subset-sum/) | §3.8 | pairs $(i,t)$ | $O(nT)$, pseudo-polynomial |
| [Optimal binary search trees](optimal-binary-search-trees/) | §3.9 | intervals $(i,k)$ | $O(n^3)$ |
| [Dynamic programming on trees](dp-on-trees/) | §3.10 | vertices, two values each | $O(n)$ |

## The pattern: smart recursion (§3.4)

1. **Formulate the problem recursively.** Write a recurrence for the whole
   problem in terms of answers to smaller subproblems. This is the hard part.
   - **Specification:** describe in plain English what the function computes,
     including its parameters.
   - **Solution:** give the recurrence, with its base cases.
2. **Build the solution from the bottom up.**
   - **Identify the subproblems:** every possible value of the arguments.
   - **Choose a memoization structure:** usually an array, indexed by the
     arguments.
   - **Identify the dependencies:** which entries each entry needs.
   - **Find a good evaluation order:** one where each entry's dependencies are
     computed before it.
   - **Analyze space and running time:**
     $\text{time} = \sum_{\text{subproblems}} \text{(time per subproblem, ignoring recursive calls)}$.
   - **Write down the algorithm.**

## Warning: greed is stupid (§3.5)

A greedy algorithm commits to whatever looks best *right now* and never
reconsiders. On problems like these it is usually **wrong**. For example,
always choosing the most frequently accessed key as the root does **not**
produce an optimal binary search tree. Before you use a greedy algorithm, you
must prove that it is correct. See [Chapter 4](../04-greedy-algorithms/) for
the rare cases where greed does work.

## Memoization versus tabulation

| | Memoization, top-down | Dynamic programming, bottom-up |
| --- | --- | --- |
| Order | determined by the recursion | chosen explicitly |
| Subproblems solved | only those that are reached | all of them |
| Overhead | recursion and hash lookups | plain loops; easy to cut space by keeping only the rows still needed |

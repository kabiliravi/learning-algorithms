# Chapter 4: Greedy Algorithms

> Erickson, *Algorithms*, Chapter 4

A greedy algorithm builds its solution one step at a time, always taking the
choice that *looks* best right now and never reconsidering. Most greedy
algorithms are **wrong**; see "Greed is stupid" in
[Chapter 3](../03-dynamic-programming/). The few that are correct need a
proof, and that proof is usually an **exchange argument**.

## Concepts with code

| Concept | Book section | Greedy rule | Time |
| --- | --- | --- | --- |
| [Storing files on tape](tape-storage/) | §4.1 | sort by $L[i]/F[i]$ | $O(n\log n)$ |
| [Scheduling classes](class-scheduling/) | §4.2 | take the class that finishes first | $O(n\log n)$ |
| [Huffman codes](huffman-codes/) | §4.4 | merge the two least frequent symbols | $O(n\log n)$ |
| [Stable matching](stable-matching/) | §4.5 | each proposer asks its best remaining choice | $O(n^2)$ |

## The general pattern (§4.3)

Prove the greedy choice correct with an **exchange argument**:

1. Assume there is an optimal solution $\mathrm{OPT}$ that differs from the
   greedy solution.
2. Find the *first* place where they differ.
3. Show that you can **exchange** that part of $\mathrm{OPT}$ for the greedy
   choice without making the solution worse.
4. Conclude by induction that the greedy solution is optimal.

More formally, the greedy choice is always contained in *some* optimal
solution. After making it, what remains is a smaller instance of the same
problem (the *optimal substructure*), and the recursion fairy handles that.

For tape storage, swapping an adjacent inverted pair changes the cost by
$\Delta = L[b]F[a] - L[a]F[b] < 0$. So an optimal order has no inversions,
which means it is sorted by $L/F$.

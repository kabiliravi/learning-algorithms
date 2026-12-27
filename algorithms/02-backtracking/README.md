# Chapter 2: Backtracking

> Erickson, *Algorithms*, Chapter 2

Backtracking is recursion applied to **search**. A backtracking algorithm
builds a solution through a sequence of decisions. At each step it tries every
choice that is still legal, lets the recursion fairy finish the rest, and
*backs up* when a choice leads nowhere. These algorithms usually take
exponential time. Several of them are the starting point for the
[dynamic programs in Chapter 3](../03-dynamic-programming/).

## Concepts with code

| Concept | Book section | Recursive question | Time |
| --- | --- | --- | --- |
| [N Queens](n-queens/) | §2.1 | Which column for the queen in row $r$? | exponential |
| [Game trees](game-trees/) | §2.2 | Is there a move to a position that is bad for the opponent? | size of the game tree |
| [Subset sum](subset-sum/) | §2.3 | Is $X[i]$ in the subset or not? | $O(2^n)$ |
| [Text segmentation](text-segmentation/) | §2.5 | Where does the first word end? | $O(2^n)$ |
| [Longest increasing subsequence](longest-increasing-subsequence/) | §2.6 and §2.7 | Is $A[j]$ next, or which element is next? | $O(2^n)$ |
| [Optimal binary search trees](optimal-binary-search-trees/) | §2.8 | Which key is the root? | $\Theta(3^n)$ |

## The general pattern (§2.4)

A backtracking algorithm makes a sequence of decisions. Each recursive call
makes **one decision** and passes the consequences to the next call:

1. Pin down the *recursive subproblem* precisely. Usually this means writing a
   function, such as $\textsc{Splittable}(i)$, whose arguments summarize
   everything the earlier decisions left behind.
2. Try every legal option for the next decision, and recurse on each.
3. Combine the results with $\lor$ for yes/no questions, $\max$ or $\min$ for
   optimization, or $\sum$ for counting.

The arguments should carry *as little information as possible* about past
decisions. Fewer distinct subproblems means a faster dynamic program later.
Text segmentation needs only an index $i$; LIS needs a pair $(i, j)$ in its
first formulation but only $i$ in its second.

## Running-time recurrences

Backtracking recurrences usually look like

$$
T(n) \le \sum_{\text{choices}} T(\text{smaller}) + \text{poly}(n),
$$

and they usually solve to an exponential such as $O(2^n)$, $\Theta(3^n)$, or
$O(n!)$.

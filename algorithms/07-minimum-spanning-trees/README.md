# Chapter 7: Minimum Spanning Trees

> Erickson, *Algorithms*, Chapter 7

Given a connected undirected graph $G=(V,E)$ with edge weights $w(e)$, a
**minimum spanning tree** is a spanning tree $T$ that minimizes

$$
w(T) = \sum_{e\in T} w(e).
$$

Typical applications are cheap network design, clustering, and approximation
algorithms for harder problems such as the traveling salesman.

## Concepts with code

| Concept | Book section | Idea | Time |
| --- | --- | --- | --- |
| [Borůvka](boruvka/) | §7.3 | every component adds its lightest outgoing edge at once | $O(E\log V)$ |
| [Jarník / Prim](jarnik-prim/) | §7.4 | grow one tree, adding its lightest outgoing edge | $O(E\log V)$ with a binary heap, $O(E+V\log V)$ with a Fibonacci heap |
| [Kruskal](kruskal/) | §7.5 | scan the edges in sorted order, using union-find | $O(E\log V)$ |

All three programs use the same 7-vertex sample graph, which also appears in
[whatever-first search](../05-basic-graph-algorithms/whatever-first-search/).
Each one finds an MST of weight $14$.

## Concepts explained here

### Distinct edge weights (§7.1)

**Lemma.** If all edge weights are distinct, the minimum spanning tree is
**unique**. Ties can always be broken consistently, for example by comparing
$(w(e), \mathrm{index}(e))$ lexicographically, so the book, and these
programs, assume distinct weights without loss of generality.

### The only minimum spanning tree algorithm (§7.2)

Every MST algorithm is an instance of one generic algorithm. Keep an
**intermediate spanning forest** $F$, which starts with no edges and is always
a subgraph of the MST. Relative to $F$, every edge is one of three kinds:

| Edge type | Definition | Fate |
| --- | --- | --- |
| **Useless** | both endpoints in the same component of $F$ | never in the MST, because it would close a cycle |
| **Safe** | the lightest edge with exactly one endpoint in some component of $F$ | **always** in the MST |
| Undecided | neither of the above | not decided yet |

**Prim's lemma.** The MST contains every safe edge. *Proof sketch:* if a safe
edge $e$ for component $C$ were missing from the MST $T$, then $T+e$ would
contain a cycle that crosses the cut $(C, V\setminus C)$ through some other
edge $e'$, which is heavier than $e$. Swapping gives
$T + e - e'$, a lighter spanning tree, a contradiction.

The MST also contains no useless edge. The generic algorithm therefore reads:

```text
repeatedly add one or more safe edges to F, until F is a spanning tree
```

The three algorithms differ only in which safe edges they add, and when:

| Algorithm | Safe edges added at each step |
| --- | --- |
| Borůvka | every component's safe edge, all at once |
| Jarník | the safe edge of the one growing tree |
| Kruskal | the lightest edge in the whole graph that is not useless |

### Further reading

Faster algorithms exist. Chazelle's runs in $O(E\,\alpha(V))$, and
Karger-Klein-Tarjan runs in expected $O(E)$ time. Whether a deterministic
linear-time MST algorithm exists remains an open problem.

# Chapter 6: Depth-First Search

> Erickson, *Algorithms*, Chapter 6

Depth-first search is whatever-first search with a **stack** as the bag, and
it is most naturally written recursively. The order in which DFS starts and
finishes vertices encodes a great deal of structure: ancestry, cycles,
topological order, and strong components. Because every memoized recursion is
a DFS of its own dependency graph, this chapter also ties graph search back to
dynamic programming.

## Concepts with code

| Concept | Book section | Idea | Time |
| --- | --- | --- | --- |
| [Preorder, postorder, and edge classification](preorder-postorder/) | §6.1 | clock times $[v.\mathrm{pre}, v.\mathrm{post}]$ are nested or disjoint; tree, forward, back, and cross edges | $O(V+E)$ |
| [Detecting cycles](cycle-detection/) | §6.2 | a directed cycle exists $\iff$ DFS finds a back edge | $O(V+E)$ |
| [Topological sort](topological-sort/) | §6.3 | reverse postorder of a DAG; implicit topological sort | $O(V+E)$ |
| [Dynamic programming in DAGs](dag-dynamic-programming/) | §6.4 | memoization = DFS in postorder of the dependency DAG; longest path and path counting | $O(V+E)$ |
| [Strong components: Kosaraju-Sharir](strong-components-kosaraju-sharir/) | §6.5 and §6.6 | DFS of $\operatorname{rev}(G)$, then peel off sink components in reverse postorder | $O(V+E)$ |
| [Strong components: Tarjan](strong-components-tarjan/) | §6.6 | one DFS with $\mathrm{low}$ values and an explicit stack | $O(V+E)$ |

## Concepts explained here

### The recursive form (§6.1)

```text
DFS(v):
  if v is unmarked
      mark v
      for each edge v->w
          DFS(w)
```

Calling `DFS` from every unmarked vertex (`DFSALL`) visits the whole graph and
builds a **depth-first forest**. Adding a clock lets the search record when
each vertex is first reached ($\mathrm{pre}$) and when it is finished
($\mathrm{post}$).

| Property | Statement |
| --- | --- |
| Parenthesis | the intervals $[u.\mathrm{pre},u.\mathrm{post}]$ and $[v.\mathrm{pre},v.\mathrm{post}]$ are disjoint or nested |
| Back-edge lemma | $u.\mathrm{post} < v.\mathrm{post}$ for an edge $u\to v$ $\iff$ $u\to v$ is a back edge |
| DAG ordering | in a DAG, every edge $u\to v$ has $u.\mathrm{post} > v.\mathrm{post}$ |

### Strong connectivity (§6.5)

$u$ and $v$ are strongly connected when $u\leadsto v$ and $v\leadsto u$. The
strong component graph $\operatorname{scc}(G)$ is a DAG. A **source**
component has no incoming edges and a **sink** component has no outgoing
edges. Both linear-time algorithms rely on one fact: the vertex with the
largest $\mathrm{post}$ value, in a DFS of the right graph, identifies a
source or sink component.

### Memoization and dynamic programming (§6.4)

The subproblems of any recurrence form a **dependency graph**, and it must be
a DAG or the recursion would never end. Memoized recursion is a DFS of that
DAG, and the iterative ("tabulated") dynamic program evaluates the same
subproblems in a reverse topological order that is fixed in advance. Every
algorithm in [Chapter 3](../03-dynamic-programming/) can be reread this way.

# Chapter 5: Basic Graph Algorithms

> Erickson, *Algorithms*, Chapter 5

Graphs model pairwise relationships: road networks, the web, dependencies
between tasks, the pixels of an image, the positions of a game. This chapter
defines the vocabulary, the data structures, and a single generic traversal,
*whatever-first search*, that underlies most graph algorithms in the book.

## Concepts with code

| Concept | Book section | Idea | Time |
| --- | --- | --- | --- |
| [Graph representations](graph-representations/) | §5.2 to §5.4 | adjacency lists versus adjacency matrix | $\Theta(V+E)$ or $\Theta(V^2)$ space |
| [Whatever-first search](whatever-first-search/) | §5.5 and §5.6 | a bag of edges; a stack, queue, or priority queue gives DFS, BFS, or best-first | $O(V+E)$ to $O(E\log V)$ |
| [Connected components](connected-components/) | §5.6 | WFSALL: restart the search from each unmarked vertex | $O(V+E)$ |
| [Flood fill](flood-fill/) | §5.7 | reduce the image to an implicit grid graph | $O(n^2)$ |

## Concepts explained here

### Introduction and history (§5.1)

Graph theory goes back to Euler's 1736 solution of the *Seven Bridges of
Königsberg*. He showed that a walk crossing every bridge exactly once is
impossible, because more than two land masses have odd degree. Later sources
of graph problems include maze solving (Trémaux's algorithm, the ancestor of
depth-first search), chemistry, and electrical networks.

### Basic definitions (§5.2)

| Term | Meaning |
| --- | --- |
| Simple graph | no loops and no parallel edges, so $E \le \binom{V}{2}$ |
| Walk, path, cycle | a sequence of adjacent vertices; a path repeats no vertex; a cycle starts and ends at the same vertex |
| Connected, component | joined by a path; a component is a maximal connected subgraph |
| Tree, forest | a connected acyclic graph, which has $E = V - 1$; an acyclic graph |
| Spanning tree | a subgraph that is a tree and contains every vertex |
| Directed graph | edges $u\to v$ are ordered pairs; $v$ is *reachable* from $u$ if a directed path leads from $u$ to $v$ |
| DAG | a directed acyclic graph |

### Directed graphs (§5.6)

Whatever-first search works unchanged on directed graphs, following edges
$v \to w$ only. It finds every vertex **reachable** from $s$ in
$O(V+E)$ time (with a stack or a queue as the bag). Reachability is not
symmetric: $v$ can be reachable from $u$ without $u$ being reachable from
$v$. That asymmetry is why
[strong connectivity](../06-depth-first-search/strong-components-kosaraju-sharir/)
needs more work.

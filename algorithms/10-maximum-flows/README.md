# Chapter 10: Maximum Flows and Minimum Cuts

> Erickson, *Algorithms*, Chapter 10

A flow network models stuff moving through a graph, such as oil, data, or
trains, from a source $s$ to a target $t$, with each edge carrying at most its
capacity $c(e)$. Two problems turn out to be dual: push as much as possible
from $s$ to $t$ (**maximum flow**), and cut the cheapest set of edges that
separates $t$ from $s$ (**minimum cut**).

## Concepts with code

| Concept | Book section | Idea | Time |
| --- | --- | --- | --- |
| [Ford-Fulkerson and the maxflow-mincut theorem](ford-fulkerson/) | §10.1 to §10.4 | augment along any residual path; read the minimum cut off $G_f$ | $O(E\,\lvert f^*\rvert)$ |
| [Flow decomposition](flow-decomposition/) | §10.5 | every flow is $\le E$ weighted paths and cycles | $O(VE)$ |
| [Edmonds-Karp](edmonds-karp/) | §10.6 | fattest paths, or shortest paths by BFS | $O(VE^2)$ |

Ford-Fulkerson and Edmonds-Karp use the same 6-vertex network, whose
maximum flow value is $23$.

## Concepts explained here

### History (chapter introduction)

Maximum flow was first studied by Soviet researchers optimizing rail
transport (Tolstoǐ 1930, Kantorovich 1939). In 1954 Harris and Ross analyzed
the Soviet rail network for the US Air Force as a *minimum cut* problem: how
to disrupt it most cheaply. That work led to Ford and Fulkerson's algorithm
and to the maxflow-mincut theorem.

### Irrational capacities (§10.4, starred subsection)

When capacities can be irrational, Ford-Fulkerson with an unlucky choice of
augmenting paths may **never terminate**, and its flow values may converge
to something strictly smaller than the maximum flow. The book's example, a
tiny network due to Zwick, uses the golden-ratio conjugate
$\phi = (\sqrt5-1)/2$, which satisfies $\phi^2 = 1-\phi$, as a capacity.
Each augmentation then reduces some residual capacity from $\phi^k$ to
$\phi^{k+1}$, forever. The Edmonds-Karp rule avoids the problem
entirely.

### Further progress (§10.7)

| Algorithm | Time |
| --- | --- |
| Dinitz (blocking flows) | $O(V^2E)$ |
| Push-relabel (Goldberg-Tarjan) | $O(VE\log(V^2/E))$ |
| Orlin, with King-Rao-Tarjan | $O(VE)$ |
| Chen, Kyng, Liu, Peng, Probst Gutenberg, Sachdeva (2022) | $E^{1+o(1)}$ |

Flows and cuts are the subject of the next chapter,
[Applications of Flows and Cuts](../11-applications-of-flows/).

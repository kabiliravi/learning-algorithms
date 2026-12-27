# Algorithms

The categories follow the chapters of Jeff Erickson's *Algorithms* (1st edition, 2019; the PDF is in
[`ebooks/`](../ebooks/)). Every chapter folder has a README that summarizes the chapter: its ideas,
definitions, and the concepts that have no code. Every concept folder has a detailed README covering the
problem, pseudocode, correctness, and analysis, with formulas in LaTeX. Each concept also has a runnable
command-line program in C, Java, Rust, Go, Python, and JavaScript.

62 concepts across 13 chapters:

| Chapter | Concepts | Topics |
| --- | --- | --- |
| [Chapter 0: Introduction](00-introduction/) | 3 | [Congressional Apportionment (Huntington-Hill)](00-introduction/congressional-apportionment/) · [Lattice Multiplication](00-introduction/lattice-multiplication/) · [Peasant Multiplication (Duplation and Mediation)](00-introduction/peasant-multiplication/) |
| [Chapter 1: Recursion](01-recursion/) | 7 | [Exponentiation (Repeated Squaring)](01-recursion/exponentiation/) · [Karatsuba Fast Multiplication](01-recursion/karatsuba-multiplication/) · [Linear-Time Selection (Median of Medians)](01-recursion/linear-time-selection/) · [Mergesort](01-recursion/mergesort/) · [Quicksort](01-recursion/quicksort/) · [Recursion Trees](01-recursion/recursion-trees/) · [Tower of Hanoi](01-recursion/tower-of-hanoi/) |
| [Chapter 2: Backtracking](02-backtracking/) | 6 | [Game Trees](02-backtracking/game-trees/) · [Longest Increasing Subsequence (Backtracking)](02-backtracking/longest-increasing-subsequence/) · [N Queens](02-backtracking/n-queens/) · [Optimal Binary Search Trees (Backtracking)](02-backtracking/optimal-binary-search-trees/) · [Subset Sum (Backtracking)](02-backtracking/subset-sum/) · [Text Segmentation (Interpunctio Verborum), Backtracking](02-backtracking/text-segmentation/) |
| [Chapter 3: Dynamic Programming](03-dynamic-programming/) | 7 | [Dynamic Programming on Trees: Maximum Independent Set](03-dynamic-programming/dp-on-trees/) · [Edit Distance](03-dynamic-programming/edit-distance/) · [Fibonacci Numbers: From Backtracking to Dynamic Programming](03-dynamic-programming/fibonacci/) · [Longest Increasing Subsequence (Dynamic Programming)](03-dynamic-programming/longest-increasing-subsequence/) · [Optimal Binary Search Trees (Dynamic Programming)](03-dynamic-programming/optimal-binary-search-trees/) · [Subset Sum (Dynamic Programming)](03-dynamic-programming/subset-sum/) · [Text Segmentation (Interpunctio Verborum Redux)](03-dynamic-programming/text-segmentation/) |
| [Chapter 4: Greedy Algorithms](04-greedy-algorithms/) | 4 | [Scheduling Classes (Interval Scheduling)](04-greedy-algorithms/class-scheduling/) · [Huffman Codes](04-greedy-algorithms/huffman-codes/) · [Stable Matching (Gale-Shapley)](04-greedy-algorithms/stable-matching/) · [Storing Files on Tape](04-greedy-algorithms/tape-storage/) |
| [Chapter 5: Basic Graph Algorithms](05-basic-graph-algorithms/) | 4 | [Connected Components](05-basic-graph-algorithms/connected-components/) · [Flood Fill (a Graph Reduction)](05-basic-graph-algorithms/flood-fill/) · [Graph Representations](05-basic-graph-algorithms/graph-representations/) · [Whatever-First Search](05-basic-graph-algorithms/whatever-first-search/) |
| [Chapter 6: Depth-First Search](06-depth-first-search/) | 6 | [Detecting Cycles](06-depth-first-search/cycle-detection/) · [Dynamic Programming in DAGs](06-depth-first-search/dag-dynamic-programming/) · [Preorder, Postorder, and Edge Classification](06-depth-first-search/preorder-postorder/) · [Strong Components: Kosaraju and Sharir's Algorithm](06-depth-first-search/strong-components-kosaraju-sharir/) · [Strong Components: Tarjan's Algorithm](06-depth-first-search/strong-components-tarjan/) · [Topological Sort](06-depth-first-search/topological-sort/) |
| [Chapter 7: Minimum Spanning Trees](07-minimum-spanning-trees/) | 3 | [Borůvka's Algorithm](07-minimum-spanning-trees/boruvka/) · [Jarník's (Prim's) Algorithm](07-minimum-spanning-trees/jarnik-prim/) · [Kruskal's Algorithm](07-minimum-spanning-trees/kruskal/) |
| [Chapter 8: Shortest Paths](08-shortest-paths/) | 4 | [The Bellman-Ford Algorithm](08-shortest-paths/bellman-ford/) · [Breadth-First Search: Unweighted Shortest Paths](08-shortest-paths/bfs-shortest-paths/) · [Shortest Paths in a DAG](08-shortest-paths/dag-shortest-paths/) · [Dijkstra's Algorithm](08-shortest-paths/dijkstra/) |
| [Chapter 9: All-Pairs Shortest Paths](09-all-pairs-shortest-paths/) | 3 | [The Floyd-Warshall Algorithm](09-all-pairs-shortest-paths/floyd-warshall/) · [Dynamic Programming and Funny Matrix Multiplication](09-all-pairs-shortest-paths/funny-matrix-multiplication/) · [Johnson's Algorithm](09-all-pairs-shortest-paths/johnson/) |
| [Chapter 10: Maximum Flows and Minimum Cuts](10-maximum-flows/) | 3 | [Edmonds-Karp: Shortest Augmenting Paths](10-maximum-flows/edmonds-karp/) · [Flow Decomposition](10-maximum-flows/flow-decomposition/) · [Ford-Fulkerson and the Maxflow-Mincut Theorem](10-maximum-flows/ford-fulkerson/) |
| [Chapter 11: Applications of Flows and Cuts](11-applications-of-flows/) | 7 | [Baseball Elimination](11-applications-of-flows/baseball-elimination/) · [Bipartite Matching](11-applications-of-flows/bipartite-matching/) · [Disjoint Path Covers](11-applications-of-flows/disjoint-path-cover/) · [Edge-Disjoint Paths](11-applications-of-flows/edge-disjoint-paths/) · [Project Selection](11-applications-of-flows/project-selection/) · [Tuple Selection: Exam Scheduling](11-applications-of-flows/tuple-selection/) · [Vertex Capacities and Vertex-Disjoint Paths](11-applications-of-flows/vertex-disjoint-paths/) |
| [Chapter 12: NP-Hardness](12-np-hardness/) | 5 | [Maximum Independent Set (from 3SAT)](12-np-hardness/3sat-to-independent-set/) · [Clique and Vertex Cover (from Independent Set)](12-np-hardness/clique-vertex-cover/) · [Graph Coloring (from 3SAT)](12-np-hardness/graph-coloring/) · [Hamiltonian Cycle](12-np-hardness/hamiltonian-cycle/) · [Satisfiability (SAT) and Brute Force](12-np-hardness/sat/) |

## Layout

```text
algorithms/<NN-chapter>/<concept>/
  README.md        problem, algorithm, correctness, analysis, how to run
  c/main.c         and README.md with build and run commands
  java/Main.java
  rust/main.rs
  go/main.go
  python/main.py
  javascript/main.js
```

Concepts that appear in two chapters, such as text segmentation, longest increasing subsequence, subset
sum, and optimal binary search trees, have one version in each: a backtracking version in Chapter 2 and a
dynamic-programming version in Chapter 3. They use the same samples so you can compare running times and
call counts.

## Running the programs

Every program runs a built-in sample when called with no arguments. Many also accept command-line
arguments, listed in each concept's README. From a concept folder:

| Language | Command | Toolchain |
| --- | --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main` | C99 compiler (add `-lm` for congressional apportionment) |
| Java | `java java/Main.java` | JDK 11+ (single-file source launch) |
| Rust | `rustc -O -o main rust/main.rs && ./main` | `rustc`, no crates |
| Go | `go run go/main.go` | Go 1.17+ |
| Python | `python python/main.py` | Python 3.10+ |
| JavaScript | `node javascript/main.js` | Node.js 14+ |

All six versions of a concept are written to print **byte-identical output**: the same samples, the same
deterministic tie-breaking, and integer arithmetic only. You can therefore check any language against any
other with `diff`. When the programs were written, the Python, JavaScript, Go, and Java versions of every
concept had been run and compared; the C and Rust versions had not yet been compiled.

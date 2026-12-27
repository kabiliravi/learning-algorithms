# Learning Algorithms

A study companion for classic algorithms, written in C, Java, Rust, Go, Python, and JavaScript. Every concept comes with an explanation (the problem, pseudocode, a correctness argument, and a running-time analysis, with formulas in LaTeX) and a runnable command-line program in all six languages. Because every version solves the same samples, you can read one idea side by side in several languages and compare how each one expresses it.

## What's inside

The [`algorithms/`](algorithms/) folder follows Jeff Erickson's textbook [*Algorithms*](https://jeffe.cs.illinois.edu/teaching/algorithms/) (1st edition, 2019), which is freely available; a copy of the PDF is in [`ebooks/`](ebooks/). Each chapter of the book is a folder, and each concept the book explains is a subfolder of it. 62 concepts across 13 chapters:

| Chapter | Concepts | Highlights |
| --- | --- | --- |
| [0. Introduction](algorithms/00-introduction/) | 3 | lattice and peasant multiplication, congressional apportionment |
| [1. Recursion](algorithms/01-recursion/) | 7 | Tower of Hanoi, mergesort, quicksort, linear-time selection, Karatsuba |
| [2. Backtracking](algorithms/02-backtracking/) | 6 | n-queens, game trees, subset sum, longest increasing subsequence |
| [3. Dynamic Programming](algorithms/03-dynamic-programming/) | 7 | Fibonacci, edit distance, optimal binary search trees, DP on trees |
| [4. Greedy Algorithms](algorithms/04-greedy-algorithms/) | 4 | class scheduling, Huffman codes, stable matching |
| [5. Basic Graph Algorithms](algorithms/05-basic-graph-algorithms/) | 4 | representations, whatever-first search, components, flood fill |
| [6. Depth-First Search](algorithms/06-depth-first-search/) | 6 | topological sort, DP in DAGs, strong components |
| [7. Minimum Spanning Trees](algorithms/07-minimum-spanning-trees/) | 3 | Borůvka, Jarník (Prim), Kruskal |
| [8. Shortest Paths](algorithms/08-shortest-paths/) | 4 | BFS, DAG shortest paths, Dijkstra, Bellman-Ford |
| [9. All-Pairs Shortest Paths](algorithms/09-all-pairs-shortest-paths/) | 3 | Johnson, min-plus matrix multiplication, Floyd-Warshall |
| [10. Maximum Flows and Minimum Cuts](algorithms/10-maximum-flows/) | 3 | Ford-Fulkerson, flow decomposition, Edmonds-Karp |
| [11. Applications of Flows and Cuts](algorithms/11-applications-of-flows/) | 7 | bipartite matching, baseball elimination, project selection |
| [12. NP-Hardness](algorithms/12-np-hardness/) | 5 | SAT, reductions, vertex cover, 3-coloring, Hamiltonian cycle |

The [algorithms index](algorithms/README.md) links every concept. The same explanations are also published as a browsable [wiki](https://github.com/kabiliravi/learning-algorithms/wiki), with one page per chapter and per concept.

## How to read it

Every level of the tree has a README:

- **Chapter READMEs** summarize the chapter, link its concepts, and explain the ideas that have no program of their own, such as P vs NP, the exchange argument, and the maxflow-mincut theorem.
- **Concept READMEs** cite the book section and give the problem, the algorithm in the book's pseudocode style, why it is correct, a complexity table, and the commands to run every version.
- **Language READMEs** give the build and run commands for that one implementation.

Some ideas appear twice on purpose: text segmentation, subset sum, longest increasing subsequence, and optimal binary search trees each have a backtracking version (chapter 2) and a dynamic-programming version (chapter 3), run on the same inputs so you can see the speedup in the printed call counts.

## Quick start

Pick a concept folder and run any version. With no arguments, each program runs built-in samples; many also accept arguments, listed in the concept's README.

```sh
cd algorithms/08-shortest-paths/dijkstra

python python/main.py
node javascript/main.js
go run go/main.go
java java/Main.java
gcc -O2 -o main c/main.c && ./main
rustc -O -o main rust/main.rs && ./main
```

| Language | Toolchain |
| --- | --- |
| C | any C99 compiler (gcc, clang, or MSVC); `-lm` for congressional apportionment |
| Java | JDK 11+ (runs a single source file directly) |
| Rust | `rustc`; no Cargo project or crates needed |
| Go | Go 1.17+ |
| Python | Python 3.10+ |
| JavaScript | Node.js 14+ |

Every program uses only its language's standard library.

## How the code is written

- **One file per language.** `main.c`, `Main.java`, `main.rs`, `main.go`, `main.py`, `main.js`, each runnable on its own, with no build system.
- **Identical output.** All six versions print exactly the same text: the same samples, the same formatting, deterministic tie-breaking (by index), and integer arithmetic only. Checking a version is a `diff` against another:

  ```sh
  diff <(python python/main.py) <(go run go/main.go)
  ```

- **Faithful to the book.** Names, recurrences, and structure follow Erickson's presentation, so the code can be read alongside the text.

**Current status:** the Python, JavaScript, Go, and Java versions of all 62 concepts have been run and produce identical output. The C and Rust versions are written but have not been compiled yet.

## Repository layout

```text
algorithms/<NN-chapter>/<concept>/
  README.md            explanation, analysis, run commands
  c/          main.c       + README.md
  java/       Main.java    + README.md
  rust/       main.rs      + README.md
  go/         main.go      + README.md
  python/     main.py      + README.md
  javascript/ main.js      + README.md
ebooks/        the source textbook
```

## Contributing

To add a topic, follow the same layout: a concept README, plus one implementation per language in its own subdirectory with a short README of build and test commands. Use the same examples and edge cases across languages, and keep the outputs identical so they can be compared with `diff`.

## Wiki

The [wiki](https://github.com/kabiliravi/learning-algorithms/wiki) presents the same explanations as linked pages: a home page with every chapter, one page per chapter and per concept, and links from each concept to its source files. The wiki is its own git repository (`https://github.com/kabiliravi/learning-algorithms.wiki.git`), edited and pushed directly. When you add or change a topic here, update its wiki page as well; see [Adding a Topic](https://github.com/kabiliravi/learning-algorithms/wiki/Adding-a-Topic).

## License

The code and explanations in this repository are licensed under the GNU General Public License v3.0. The textbook in `ebooks/` is Jeff Erickson's work and keeps its own license (Creative Commons Attribution 4.0).

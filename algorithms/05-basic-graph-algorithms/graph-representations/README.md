# Graph Representations

> Erickson, *Algorithms*, Chapter 5 §5.2 "Basic Definitions", §5.3 "Representations and Examples", and §5.4 "Data Structures" (Adjacency Lists, Adjacency Matrices, Comparison)

## Definitions

A **graph** $G = (V, E)$ consists of a set of **vertices** $V$ and a set of
**edges** $E$. In an *undirected* graph each edge is an unordered pair
$\{u,v\}$; in a *directed* graph each edge is an ordered pair $u \to v$. The
book writes $V$ and $E$ both for the sets and for their sizes. A simple
undirected graph satisfies

$$
0 \le E \le \binom{V}{2} = \frac{V(V-1)}{2}, \qquad \sum_{v\in V}\deg(v) = 2E
$$

(the second identity is the *handshake lemma*). Other terms the book defines
include *neighbor*, *degree*, *subgraph*, *walk*, *path*, *cycle*,
*connected*, *component*, *tree*, *forest*, *spanning tree*, *DAG*, and
*reachable*.

## Adjacency lists

Store an array of lists, where list $v$ holds the neighbors of $v$. Space is
$\Theta(V + E)$. Listing the neighbors of $v$ takes $O(1 + \deg v)$ time, and
testing whether $uv$ is an edge takes $O(1 + \deg u)$ time (or $O(1)$ expected
time if each list is a hash table).

## Adjacency matrix

Store a $V\times V$ array $A$ with

$$
A[u,v] =
\begin{cases}
1 & uv \in E\\
0 & \text{otherwise.}
\end{cases}
$$

Space is $\Theta(V^2)$. An edge test takes $O(1)$ time, but listing the
neighbors of a vertex takes $\Theta(V)$ time, even for an isolated vertex.

## Comparison

| Operation | Adjacency list | Adjacency matrix |
| --- | --- | --- |
| Space | $\Theta(V+E)$ | $\Theta(V^2)$ |
| Is $uv$ an edge? | $O(1 + \deg u)$ | $O(1)$ |
| List the neighbors of $v$ | $O(1 + \deg v)$ | $\Theta(V)$ |
| List all edges | $\Theta(V+E)$ | $\Theta(V^2)$ |
| Insert an edge | $O(1)$ | $O(1)$ |

**The book's default.** Assume adjacency lists unless stated otherwise. Most
graphs that occur in practice are *sparse*, meaning $E = o(V^2)$.

## Run it

The program builds both representations of an 8-vertex graph, prints them,
and compares the cost of answering edge queries with each.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main` |
| Java | `java java/Main.java` |
| Rust | `rustc -O -o main rust/main.rs && ./main` |
| Go | `go run go/main.go` |
| Python | `python python/main.py` |
| JavaScript | `node javascript/main.js` |

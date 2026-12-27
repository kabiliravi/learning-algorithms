# Clique and Vertex Cover (from Independent Set)

> Erickson, *Algorithms*, Chapter 12 §12.9 "Clique and Vertex Cover (from Independent Set)"

## Problems

| Problem | Asks for |
| --- | --- |
| MaxIndSet | the largest set with **no** edges inside |
| MaxClique | the largest set with **all** edges inside |
| MinVertexCover | the smallest set touching **every** edge |

## The equivalences

For any graph $G=(V,E)$ with complement $\overline G$ and any
$S\subseteq V$:

$$
S \text{ independent in } G
\iff
S \text{ is a clique in } \overline G
\iff
V\setminus S \text{ is a vertex cover of } G .
$$

The second equivalence holds because an edge with neither endpoint in
$V\setminus S$ would have both endpoints in $S$. Consequently

$$
\alpha(G) = \omega(\overline G),
\qquad
\tau(G) = |V| - \alpha(G),
$$

where $\alpha$ is the independence number, $\omega$ the clique number, and
$\tau$ the vertex cover number. Each of these reductions takes polynomial
time, at most $O(V^2)$ to build $\overline G$, so all three problems are
NP-hard.

## Run it

The program brute-forces all $2^7$ subsets. It shows that the maximum
independent set and the maximum clique of the complement coincide, and that
removing the independent set leaves a minimum vertex cover of size
$7-3=4$. Several minimum covers exist; the program prints the first one it
finds and the complement of the independent set, which is also minimum.

| Language | Command (run from this folder) |
| --- | --- |
| C | `gcc -O2 -o main c/main.c && ./main` |
| Java | `java java/Main.java` |
| Rust | `rustc -O -o main rust/main.rs && ./main` |
| Go | `go run go/main.go` |
| Python | `python python/main.py` |
| JavaScript | `node javascript/main.js` |

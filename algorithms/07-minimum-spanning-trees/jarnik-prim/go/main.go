// Jarnik's (Prim's) minimum spanning tree algorithm (Erickson, Algorithms, Section 7.4).
// Usage: go run main.go [S]   -- start vertex S (default 0).
// Grows one tree from S, always adding the lightest edge with exactly one endpoint in the tree.
// The priority queue is a linear scan over vertices; ties are broken by edge index.
package main

import (
	"fmt"
	"os"
	"strconv"
)

const N = 7

var edges = [][3]int{{0, 1, 4}, {0, 2, 1}, {1, 2, 2}, {1, 3, 5}, {2, 3, 8}, {2, 4, 10}, {3, 4, 2}, {3, 5, 6}, {4, 5, 3}, {5, 6, 1}}

func less(i, j int) bool {
	return edges[i][2] < edges[j][2] || (edges[i][2] == edges[j][2] && i < j)
}

func main() {
	s := 0
	if len(os.Args) > 1 {
		s, _ = strconv.Atoi(os.Args[1])
	}
	adj := make([][][2]int, N)
	for i, e := range edges {
		adj[e[0]] = append(adj[e[0]], [2]int{e[1], i})
		adj[e[1]] = append(adj[e[1]], [2]int{e[0], i})
	}
	inTree := make([]bool, N)
	best := make([]int, N) // best[v]: lightest edge tree->v
	for i := range best {
		best[i] = -1
	}
	inTree[s] = true
	for _, p := range adj[s] {
		best[p[0]] = p[1]
	}
	fmt.Printf("Jarnik/Prim from vertex %d\n", s)
	total := 0
	for step := 0; step < N-1; step++ {
		v := -1
		for x := 0; x < N; x++ { // extract-min
			if !inTree[x] && best[x] != -1 && (v == -1 || less(best[x], best[v])) {
				v = x
			}
		}
		if v == -1 {
			break // graph is disconnected
		}
		e := edges[best[v]]
		inTree[v] = true
		total += e[2]
		fmt.Printf("  add (%d,%d) w=%d -> vertex %d joins the tree\n", e[0], e[1], e[2], v)
		for _, p := range adj[v] { // decrease-key
			x, i := p[0], p[1]
			if !inTree[x] && (best[x] == -1 || less(i, best[x])) {
				best[x] = i
			}
		}
	}
	fmt.Printf("MST total weight %d\n", total)
}

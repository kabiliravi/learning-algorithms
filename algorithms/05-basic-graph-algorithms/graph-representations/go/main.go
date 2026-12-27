// Graph representations: adjacency lists vs adjacency matrix (Erickson, Algorithms, Sections 5.3-5.4).
// Usage: go run main.go   -- builds both structures for a sample undirected graph.
package main

import (
	"fmt"
	"sort"
	"strconv"
	"strings"
)

const N = 8

var edges = [][2]int{{0, 1}, {0, 2}, {1, 2}, {1, 3}, {2, 4}, {3, 4}, {3, 5}, {6, 7}}

func join(a []int) string {
	s := make([]string, len(a))
	for i, v := range a {
		s[i] = strconv.Itoa(v)
	}
	return strings.Join(s, " ")
}

func yes(b bool) string {
	if b {
		return "yes"
	}
	return "no"
}

func main() {
	adj := make([][]int, N) // adjacency lists: O(V + E) space
	var mat [N][N]int       // adjacency matrix: O(V^2) space
	for _, e := range edges {
		u, v := e[0], e[1]
		adj[u] = append(adj[u], v)
		adj[v] = append(adj[v], u)
		mat[u][v], mat[v][u] = 1, 1
	}
	for _, l := range adj {
		sort.Ints(l)
	}
	fmt.Printf("Undirected graph with V=%d, E=%d\n", N, len(edges))
	fmt.Println("adjacency lists:")
	for v := 0; v < N; v++ {
		fmt.Printf("  %d: %s\n", v, join(adj[v]))
	}
	fmt.Println("adjacency matrix:")
	total := 0
	var degs []string
	for v := 0; v < N; v++ {
		fmt.Println("  " + join(mat[v][:]))
		degs = append(degs, fmt.Sprintf("%d:%d", v, len(adj[v])))
		total += len(adj[v])
	}
	fmt.Println("degrees: " + strings.Join(degs, " "))
	fmt.Printf("sum of degrees = %d = 2E\n", total)
	for _, q := range [][2]int{{3, 4}, {0, 5}} {
		u, v := q[0], q[1]
		inList := false
		for _, w := range adj[u] {
			if w == v {
				inList = true
			}
		}
		fmt.Printf("edge %d-%d? list: %s (scanned %d entries), matrix: %s (1 lookup)\n", u, v, yes(inList), len(adj[u]), yes(mat[u][v] == 1))
	}
	fmt.Printf("storage: lists %d cells, matrix %d cells\n", N+2*len(edges), N*N)
}

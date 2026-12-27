// Single-source shortest paths in a DAG: relax edges in topological order
// (Erickson, Algorithms, Section 8.5). Negative edge weights are fine.
// Usage: go run main.go [S]   -- source vertex S (default 0).
package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

const N = 8

var edges = [][3]int{{0, 1, 5}, {0, 2, 3}, {1, 2, 2}, {1, 3, 1}, {2, 3, 7}, {2, 4, 4}, {2, 5, 2},
	{3, 4, -1}, {3, 5, 1}, {4, 5, -2}, {6, 0, 1}, {6, 7, 4}}

func main() {
	s := 0
	if len(os.Args) > 1 {
		s, _ = strconv.Atoi(os.Args[1])
	}
	adj := make([][][2]int, N)
	for _, e := range edges {
		adj[e[0]] = append(adj[e[0]], [2]int{e[1], e[2]})
	}
	seen := make([]bool, N)
	var post []int
	var dfs func(v int) // topological order = reverse DFS postorder
	dfs = func(v int) {
		seen[v] = true
		for _, e := range adj[v] {
			if !seen[e[0]] {
				dfs(e[0])
			}
		}
		post = append(post, v)
	}
	for v := 0; v < N; v++ {
		if !seen[v] {
			dfs(v)
		}
	}
	order := make([]int, N)
	for i := range post {
		order[i] = post[N-1-i]
	}
	dist := make([]int, N)
	finite := make([]bool, N) // false = infinity
	pred := make([]int, N)
	for i := range pred {
		pred[i] = -1
	}
	dist[s], finite[s] = 0, true
	for _, u := range order {
		if !finite[u] {
			continue
		}
		for _, e := range adj[u] { // relax every tense edge out of u
			v, w := e[0], e[1]
			if !finite[v] || dist[u]+w < dist[v] {
				dist[v], finite[v], pred[v] = dist[u]+w, true, u
			}
		}
	}
	os_ := make([]string, N)
	for i, v := range order {
		os_[i] = strconv.Itoa(v)
	}
	fmt.Printf("DAG shortest paths from %d; topological order [%s]\n", s, strings.Join(os_, ", "))
	for v := 0; v < N; v++ {
		if !finite[v] {
			fmt.Printf("  %d: unreachable\n", v)
			continue
		}
		path := []string{strconv.Itoa(v)}
		for x := v; x != s; {
			x = pred[x]
			path = append([]string{strconv.Itoa(x)}, path...)
		}
		fmt.Printf("  %d: dist %2d, path %s\n", v, dist[v], strings.Join(path, " -> "))
	}
}

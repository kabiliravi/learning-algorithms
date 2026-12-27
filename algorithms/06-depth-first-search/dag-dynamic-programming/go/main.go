// Dynamic programming in DAGs: longest path to a target and number of paths,
// evaluated in DFS postorder (Erickson, Algorithms, Section 6.4).
// Usage: go run main.go [S T]   -- source and target vertices (default 0 and 4).
package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

const N = 9

var edges = [][3]int{{0, 1, 3}, {0, 2, 2}, {1, 3, 4}, {2, 3, 1}, {3, 4, 2}, {2, 5, 7}, {5, 4, 1}, {6, 5, 2}, {6, 7, 3}, {7, 4, 5}, {4, 8, 1}}

func main() {
	s, t := 0, 4
	if len(os.Args) == 3 {
		s, _ = strconv.Atoi(os.Args[1])
		t, _ = strconv.Atoi(os.Args[2])
	}
	adj := make([][][2]int, N)
	for _, e := range edges {
		adj[e[0]] = append(adj[e[0]], [2]int{e[1], e[2]})
	}
	llp := make([]int, N)     // LLP(v): longest path v ~> t
	has := make([]bool, N)    // false means "no path to t" (-infinity)
	next := make([]int, N)
	paths := make([]int, N)
	done := make([]bool, N)
	var dfs func(v int) // memoized recursion = DP in postorder
	dfs = func(v int) {
		done[v] = true
		next[v] = -1
		if v == t {
			llp[v], has[v], paths[v] = 0, true, 1
			return
		}
		for _, e := range adj[v] {
			w, wt := e[0], e[1]
			if !done[w] {
				dfs(w)
			}
			paths[v] += paths[w]
			if has[w] && (!has[v] || wt+llp[w] > llp[v]) {
				llp[v], has[v], next[v] = wt+llp[w], true, w
			}
		}
	}
	for v := 0; v < N; v++ {
		if !done[v] {
			dfs(v)
		}
	}
	fmt.Printf("Longest paths to t=%d in a weighted DAG with V=%d, E=%d\n", t, N, len(edges))
	for v := 0; v < N; v++ {
		shown := "-inf"
		if has[v] {
			shown = strconv.Itoa(llp[v])
		}
		fmt.Printf("  LLP(%d) = %4s, paths to t = %d\n", v, shown, paths[v])
	}
	if !has[s] {
		fmt.Printf("no path from %d to %d\n", s, t)
		return
	}
	path := []string{strconv.Itoa(s)}
	for v := s; v != t; {
		v = next[v]
		path = append(path, strconv.Itoa(v))
	}
	fmt.Printf("longest path %d ~> %d: %s (length %d)\n", s, t, strings.Join(path, " -> "), llp[s])
}

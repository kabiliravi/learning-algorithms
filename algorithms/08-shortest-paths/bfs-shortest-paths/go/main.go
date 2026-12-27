// Breadth-first search: shortest paths in an unweighted directed graph (Erickson, Algorithms, Section 8.4).
// Usage: go run main.go [S]   -- source vertex S (default 0).
package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

const N = 8

var edges = [][2]int{{0, 1}, {0, 2}, {1, 3}, {2, 3}, {2, 4}, {3, 5}, {4, 5}, {5, 6}, {4, 6}, {6, 0}}

func main() {
	s := 0
	if len(os.Args) > 1 {
		s, _ = strconv.Atoi(os.Args[1])
	}
	adj := make([][]int, N)
	for _, e := range edges {
		adj[e[0]] = append(adj[e[0]], e[1])
	}
	dist := make([]int, N) // -1 = infinity
	pred := make([]int, N)
	for i := range dist {
		dist[i], pred[i] = -1, -1
	}
	dist[s] = 0
	queue := []int{s}
	for head := 0; head < len(queue); head++ {
		u := queue[head]
		for _, v := range adj[u] {
			if dist[v] == -1 {
				dist[v], pred[v] = dist[u]+1, u
				queue = append(queue, v)
			}
		}
	}
	fmt.Printf("BFS shortest paths from %d (V=%d, E=%d)\n", s, N, len(edges))
	for v := 0; v < N; v++ {
		if dist[v] == -1 {
			fmt.Printf("  %d: unreachable\n", v)
			continue
		}
		path := []string{strconv.Itoa(v)}
		for x := v; x != s; {
			x = pred[x]
			path = append([]string{strconv.Itoa(x)}, path...)
		}
		fmt.Printf("  %d: dist %d, path %s\n", v, dist[v], strings.Join(path, " -> "))
	}
}

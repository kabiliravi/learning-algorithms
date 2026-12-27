// Dijkstra's single-source shortest-path algorithm (Erickson, Algorithms, Section 8.6).
// Usage: go run main.go [S]   -- source vertex S (default 0).
// The graph is the shared undirected sample (each edge usable in both directions, all
// weights non-negative). The priority queue is a linear scan; ties go to the smaller vertex.
package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

const (
	N   = 7
	INF = 1 << 60
)

var edges = [][3]int{{0, 1, 4}, {0, 2, 1}, {1, 2, 2}, {1, 3, 5}, {2, 3, 8}, {2, 4, 10}, {3, 4, 2}, {3, 5, 6}, {4, 5, 3}, {5, 6, 1}}

func main() {
	s := 0
	if len(os.Args) > 1 {
		s, _ = strconv.Atoi(os.Args[1])
	}
	adj := make([][][2]int, N)
	for _, e := range edges {
		adj[e[0]] = append(adj[e[0]], [2]int{e[1], e[2]})
		adj[e[1]] = append(adj[e[1]], [2]int{e[0], e[2]})
	}
	dist := make([]int, N)
	pred := make([]int, N)
	done := make([]bool, N)
	for i := range dist {
		dist[i], pred[i] = INF, -1
	}
	dist[s] = 0
	fmt.Printf("Dijkstra from %d\n", s)
	for step := 0; step < N; step++ {
		u := -1
		for x := 0; x < N; x++ { // EXTRACTMIN
			if !done[x] && dist[x] < INF && (u == -1 || dist[x] < dist[u]) {
				u = x
			}
		}
		if u == -1 {
			break
		}
		done[u] = true
		var relaxed []string
		for _, e := range adj[u] { // relax every tense edge out of u
			v, w := e[0], e[1]
			if dist[u]+w < dist[v] {
				dist[v], pred[v] = dist[u]+w, u
				relaxed = append(relaxed, fmt.Sprintf("%d:%d", v, dist[v]))
			}
		}
		r := "nothing"
		if len(relaxed) > 0 {
			r = strings.Join(relaxed, ", ")
		}
		fmt.Printf("  scan %d (dist %d); relaxed %s\n", u, dist[u], r)
	}
	fmt.Println("shortest path tree:")
	for v := 0; v < N; v++ {
		if dist[v] == INF {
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

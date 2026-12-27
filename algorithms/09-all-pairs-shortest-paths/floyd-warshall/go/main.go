// Floyd-Warshall all-pairs shortest paths (Erickson, Algorithms, Section 9.8).
// Usage: go run main.go   -- runs on a built-in directed graph with negative edges.
// dist[u][v] after round r = shortest path from u to v whose intermediate vertices are all < r.
package main

import (
	"fmt"
	"strconv"
	"strings"
)

const (
	N   = 5
	INF = 1 << 40
)

var edges = [][3]int{{0, 1, 6}, {0, 2, 7}, {1, 2, 8}, {1, 3, 5}, {1, 4, -4}, {2, 3, -3}, {2, 4, 9}, {3, 1, -2}, {4, 0, 2}, {4, 3, 7}}

func show(d [N][N]int) {
	fmt.Print("       ")
	for v := 0; v < N; v++ {
		fmt.Printf("%5d", v)
	}
	fmt.Println()
	for u := 0; u < N; u++ {
		fmt.Printf("  %3d: ", u)
		for v := 0; v < N; v++ {
			if d[u][v] >= INF/2 {
				fmt.Printf("%5s", "inf")
			} else {
				fmt.Printf("%5d", d[u][v])
			}
		}
		fmt.Println()
	}
}

func main() {
	var dist, next [N][N]int
	for u := 0; u < N; u++ {
		for v := 0; v < N; v++ {
			dist[u][v], next[u][v] = INF, -1
		}
		dist[u][u], next[u][u] = 0, u
	}
	for _, e := range edges {
		dist[e[0]][e[1]], next[e[0]][e[1]] = e[2], e[1]
	}
	for r := 0; r < N; r++ { // allow r as an intermediate vertex
		for u := 0; u < N; u++ {
			for v := 0; v < N; v++ {
				if dist[u][r] < INF/2 && dist[r][v] < INF/2 && dist[u][r]+dist[r][v] < dist[u][v] {
					dist[u][v], next[u][v] = dist[u][r]+dist[r][v], next[u][r]
				}
			}
		}
	}
	fmt.Printf("Floyd-Warshall on V=%d, E=%d\n", N, len(edges))
	for v := 0; v < N; v++ {
		if dist[v][v] < 0 {
			fmt.Println("negative cycle detected (dist[v][v] < 0)")
			return
		}
	}
	show(dist)
	for _, p := range [][2]int{{2, 0}, {3, 4}} {
		s, t := p[0], p[1]
		path := []string{strconv.Itoa(s)}
		for x := s; x != t; {
			x = next[x][t]
			path = append(path, strconv.Itoa(x))
		}
		fmt.Printf("path %d ~> %d: %s (length %d)\n", s, t, strings.Join(path, " -> "), dist[s][t])
	}
}

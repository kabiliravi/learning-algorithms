// Johnson's all-pairs shortest paths: reweight with Bellman-Ford potentials, then run
// Dijkstra from every vertex (Erickson, Algorithms, Section 9.3).
// Usage: go run main.go   -- runs on a built-in directed graph with negative edges.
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

func potentials() ([]int, bool) { // Bellman-Ford from a new vertex q with 0-weight edges to every vertex
	h := make([]int, N)
	for r := 0; r < N; r++ {
		for _, e := range edges {
			if h[e[0]]+e[2] < h[e[1]] {
				h[e[1]] = h[e[0]] + e[2]
			}
		}
	}
	for _, e := range edges {
		if h[e[0]]+e[2] < h[e[1]] {
			return nil, false
		}
	}
	return h, true
}

func dijkstra(s int, adj [][][2]int) []int {
	dist := make([]int, N)
	done := make([]bool, N)
	for i := range dist {
		dist[i] = INF
	}
	dist[s] = 0
	for step := 0; step < N; step++ {
		u := -1
		for x := 0; x < N; x++ {
			if !done[x] && dist[x] < INF && (u == -1 || dist[x] < dist[u]) {
				u = x
			}
		}
		if u == -1 {
			break
		}
		done[u] = true
		for _, e := range adj[u] {
			if dist[u]+e[1] < dist[e[0]] {
				dist[e[0]] = dist[u] + e[1]
			}
		}
	}
	return dist
}

func main() {
	fmt.Printf("Johnson on V=%d, E=%d\n", N, len(edges))
	h, ok := potentials()
	if !ok {
		fmt.Println("negative cycle detected")
		return
	}
	hs := make([]string, N)
	for i, x := range h {
		hs[i] = strconv.Itoa(x)
	}
	fmt.Printf("potentials h = [%s]\n", strings.Join(hs, ", "))
	adj := make([][][2]int, N)
	var rw []string
	for _, e := range edges {
		u, v, w := e[0], e[1], e[2]
		w2 := w + h[u] - h[v] // w'(u->v) = h(u) + w(u->v) - h(v) >= 0
		adj[u] = append(adj[u], [2]int{v, w2})
		rw = append(rw, fmt.Sprintf("%d->%d:%d=>%d", u, v, w, w2))
	}
	fmt.Println("reweighted edges: " + strings.Join(rw, ", "))
	var dist [N][N]int
	for s := 0; s < N; s++ {
		d := dijkstra(s, adj)
		for v := 0; v < N; v++ {
			if d[v] >= INF {
				dist[s][v] = INF
			} else {
				dist[s][v] = d[v] - h[s] + h[v] // undo the reweighting
			}
		}
	}
	fmt.Println("distances:")
	show(dist)
}

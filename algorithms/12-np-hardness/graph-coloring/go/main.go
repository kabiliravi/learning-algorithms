// 3-coloring by backtracking (Erickson, Algorithms, Section 12.10).
// Usage: go run main.go   -- tries to 3-color three built-in graphs.
// Vertices are colored in index order, colors tried in order 0, 1, 2.
package main

import (
	"fmt"
	"strings"
)

type graph struct {
	name  string
	n     int
	edges [][2]int
}

var names = []string{"red", "green", "blue"}

func threeColor(n int, edges [][2]int) ([]int, int) {
	adj := make([][]int, n)
	for _, e := range edges {
		adj[e[0]] = append(adj[e[0]], e[1])
		adj[e[1]] = append(adj[e[1]], e[0])
	}
	color := make([]int, n)
	for i := range color {
		color[i] = -1
	}
	calls := 0
	var extend func(v int) bool
	extend = func(v int) bool {
		calls++
		if v == n {
			return true
		}
		for c := 0; c < 3; c++ {
			ok := true
			for _, w := range adj[v] {
				if color[w] == c {
					ok = false
				}
			}
			if ok {
				color[v] = c
				if extend(v + 1) {
					return true
				}
			}
		}
		color[v] = -1
		return false
	}
	if extend(0) {
		return color, calls
	}
	return nil, calls
}

func main() {
	graphs := []graph{
		{"Petersen graph", 10, [][2]int{{0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 0}, {0, 5}, {1, 6}, {2, 7}, {3, 8}, {4, 9}, {5, 7}, {7, 9}, {9, 6}, {6, 8}, {8, 5}}},
		{"K4", 4, [][2]int{{0, 1}, {0, 2}, {0, 3}, {1, 2}, {1, 3}, {2, 3}}},
		{"wheel W5 (hub 0 + 5-cycle)", 6, [][2]int{{0, 1}, {0, 2}, {0, 3}, {0, 4}, {0, 5}, {1, 2}, {2, 3}, {3, 4}, {4, 5}, {5, 1}}},
	}
	for _, g := range graphs {
		coloring, calls := threeColor(g.n, g.edges)
		if coloring == nil {
			fmt.Printf("%s: NOT 3-colorable (%d recursive calls)\n", g.name, calls)
			continue
		}
		fmt.Printf("%s: 3-colorable (%d recursive calls)\n", g.name, calls)
		var parts []string
		for v, c := range coloring {
			parts = append(parts, fmt.Sprintf("%d=%s", v, names[c]))
		}
		fmt.Println("  " + strings.Join(parts, ", "))
	}
}

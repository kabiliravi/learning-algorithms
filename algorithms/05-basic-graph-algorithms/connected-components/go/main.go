// Counting and labeling connected components with whatever-first search over all vertices
// (Erickson, Algorithms, Section 5.6 "Disconnected Graphs").
// Usage: go run main.go   -- runs on a built-in graph with three components.
package main

import (
	"fmt"
	"strconv"
	"strings"
)

const N = 11

var edges = [][2]int{{0, 1}, {0, 2}, {1, 3}, {2, 3}, {3, 4}, {4, 5}, {5, 6}, {4, 6}, {7, 8}, {8, 9}}

func countAndLabel(adj [][]int) (int, []int) {
	comp := make([]int, len(adj))
	for i := range comp {
		comp[i] = -1
	}
	count := 0
	for v := range adj { // WFSALL: start a new search at each unmarked vertex
		if comp[v] != -1 {
			continue
		}
		stack := []int{v}
		for len(stack) > 0 {
			u := stack[len(stack)-1]
			stack = stack[:len(stack)-1]
			if comp[u] == -1 {
				comp[u] = count
				for _, w := range adj[u] {
					if comp[w] == -1 {
						stack = append(stack, w)
					}
				}
			}
		}
		count++
	}
	return count, comp
}

func format(a []int) string {
	s := make([]string, len(a))
	for i, v := range a {
		s[i] = strconv.Itoa(v)
	}
	return "[" + strings.Join(s, ", ") + "]"
}

func main() {
	adj := make([][]int, N)
	for _, e := range edges {
		adj[e[0]] = append(adj[e[0]], e[1])
		adj[e[1]] = append(adj[e[1]], e[0])
	}
	count, comp := countAndLabel(adj)
	fmt.Printf("Connected components of a graph with V=%d, E=%d\n", N, len(edges))
	fmt.Printf("number of components: %d\n", count)
	fmt.Printf("component label of each vertex: %s\n", format(comp))
	for c := 0; c < count; c++ {
		var members []int
		for v := 0; v < N; v++ {
			if comp[v] == c {
				members = append(members, v)
			}
		}
		fmt.Printf("  component %d: %s\n", c, format(members))
	}
	for _, q := range [][2]int{{0, 6}, {2, 8}, {10, 10}} {
		ans := "no"
		if comp[q[0]] == comp[q[1]] {
			ans = "yes"
		}
		fmt.Printf("connected(%d, %d)? %s\n", q[0], q[1], ans)
	}
}

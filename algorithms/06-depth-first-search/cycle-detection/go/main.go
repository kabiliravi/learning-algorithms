// Detecting directed cycles with depth-first search (Erickson, Algorithms, Section 6.2).
// Usage: go run main.go   -- checks a cyclic graph and a DAG; prints a cycle if one exists.
package main

import (
	"fmt"
	"strconv"
	"strings"
)

const (
	newV = iota
	active
	finished
)

func findCycle(n int, edges [][2]int) []int {
	adj := make([][]int, n)
	for _, e := range edges {
		adj[e[0]] = append(adj[e[0]], e[1])
	}
	status := make([]int, n)
	parent := make([]int, n)
	var dfs func(v int) []int
	dfs = func(v int) []int {
		status[v] = active
		for _, w := range adj[v] {
			if status[w] == active { // back edge v->w closes a cycle
				cycle := []int{v}
				for x := v; x != w; {
					x = parent[x]
					cycle = append(cycle, x)
				}
				for l, r := 0, len(cycle)-1; l < r; l, r = l+1, r-1 {
					cycle[l], cycle[r] = cycle[r], cycle[l]
				}
				return append(cycle, w)
			}
			if status[w] == newV {
				parent[w] = v
				if found := dfs(w); found != nil {
					return found
				}
			}
		}
		status[v] = finished
		return nil
	}
	for v := 0; v < n; v++ {
		if status[v] == newV {
			if found := dfs(v); found != nil {
				return found
			}
		}
	}
	return nil
}

func main() {
	type graph struct {
		name  string
		n     int
		edges [][2]int
	}
	graphs := []graph{
		{"cyclic", 8, [][2]int{{0, 1}, {0, 2}, {0, 4}, {0, 5}, {1, 3}, {2, 3}, {2, 6}, {3, 4}, {4, 1}, {5, 6}, {6, 7}, {7, 5}}},
		{"dag", 8, [][2]int{{0, 1}, {0, 2}, {1, 3}, {2, 3}, {3, 4}, {2, 5}, {5, 4}, {6, 5}, {6, 7}, {7, 4}}},
		{"self-loop", 2, [][2]int{{0, 1}, {1, 1}}},
	}
	fmt.Println("Directed cycle detection")
	for _, g := range graphs {
		cycle := findCycle(g.n, g.edges)
		if cycle == nil {
			fmt.Printf("%s: acyclic (a DAG)\n", g.name)
			continue
		}
		parts := make([]string, len(cycle))
		for i, v := range cycle {
			parts[i] = strconv.Itoa(v)
		}
		fmt.Printf("%s: cycle %s\n", g.name, strings.Join(parts, " -> "))
	}
}

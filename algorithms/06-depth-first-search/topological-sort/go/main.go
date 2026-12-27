// Topological sort of a DAG by reversing the DFS postorder (Erickson, Algorithms, Section 6.3).
// Usage: go run main.go   -- sorts a built-in DAG of tasks with dependencies.
package main

import (
	"fmt"
	"strconv"
	"strings"
)

var tasks = []string{"shop", "chop", "boil", "mix", "serve", "bake", "preheat", "grease"}
var edges = [][2]int{{0, 1}, {0, 2}, {1, 3}, {2, 3}, {3, 4}, {2, 5}, {5, 4}, {6, 5}, {6, 7}, {7, 4}}

func topologicalSort(n int, adj [][]int) []int {
	seen := make([]bool, n)
	var postorder []int
	var dfs func(v int)
	dfs = func(v int) {
		seen[v] = true
		for _, w := range adj[v] {
			if !seen[w] {
				dfs(w)
			}
		}
		postorder = append(postorder, v) // v finishes after everything it can reach
	}
	for v := 0; v < n; v++ {
		if !seen[v] {
			dfs(v)
		}
	}
	for l, r := 0, len(postorder)-1; l < r; l, r = l+1, r-1 { // reverse postorder
		postorder[l], postorder[r] = postorder[r], postorder[l]
	}
	return postorder
}

func main() {
	n := len(tasks)
	adj := make([][]int, n)
	for _, e := range edges {
		adj[e[0]] = append(adj[e[0]], e[1])
	}
	order := topologicalSort(n, adj)
	position := make([]int, n)
	ids := make([]string, n)
	names := make([]string, n)
	for i, v := range order {
		position[v] = i
		ids[i] = strconv.Itoa(v)
		names[i] = tasks[v]
	}
	var es []string
	ok := "yes"
	for _, e := range edges {
		es = append(es, tasks[e[0]]+"->"+tasks[e[1]])
		if position[e[0]] >= position[e[1]] {
			ok = "no"
		}
	}
	fmt.Println("Topological sort (reverse postorder)")
	fmt.Println("edges: " + strings.Join(es, ", "))
	fmt.Println("order (vertex ids): [" + strings.Join(ids, ", ") + "]")
	fmt.Println("order (names): " + strings.Join(names, " "))
	fmt.Println("every edge points forward: " + ok)
}

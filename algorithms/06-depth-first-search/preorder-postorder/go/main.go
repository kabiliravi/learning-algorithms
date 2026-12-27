// Depth-first search: preorder, postorder, clock times and edge classification
// (Erickson, Algorithms, Section 6.1).
// Usage: go run main.go   -- runs DFSALL on a built-in directed graph.
package main

import (
	"fmt"
	"strconv"
	"strings"
)

const N = 8

var edges = [][2]int{{0, 1}, {0, 2}, {0, 4}, {0, 5}, {1, 3}, {2, 3}, {2, 6}, {3, 4}, {4, 1}, {5, 6}, {6, 7}, {7, 5}}
var adj [N][]int
var pre, post, parent [N]int
var preorder, postorder []int
var clock int

func dfs(v int) {
	clock++
	pre[v] = clock // v becomes active
	preorder = append(preorder, v)
	for _, w := range adj[v] {
		if pre[w] == 0 {
			parent[w] = v
			dfs(w)
		}
	}
	clock++
	post[v] = clock // v is finished
	postorder = append(postorder, v)
}

func format(a []int) string {
	s := make([]string, len(a))
	for i, v := range a {
		s[i] = strconv.Itoa(v)
	}
	return "[" + strings.Join(s, ", ") + "]"
}

func main() {
	for _, e := range edges {
		adj[e[0]] = append(adj[e[0]], e[1])
	}
	for v := range parent {
		parent[v] = -1
	}
	for v := 0; v < N; v++ { // DFSALL
		if pre[v] == 0 {
			dfs(v)
		}
	}
	fmt.Printf("DFS of a directed graph with V=%d, E=%d\n", N, len(edges))
	for v := 0; v < N; v++ {
		fmt.Printf("  vertex %d: [pre %2d, post %2d] parent %d\n", v, pre[v], post[v], parent[v])
	}
	fmt.Printf("preorder  %s\n", format(preorder))
	fmt.Printf("postorder %s\n", format(postorder))
	for _, e := range edges { // compare the active intervals [pre, post]
		u, v := e[0], e[1]
		kind := "cross"
		switch {
		case parent[v] == u:
			kind = "tree"
		case pre[u] < pre[v] && post[v] < post[u]:
			kind = "forward"
		case pre[v] <= pre[u] && post[u] <= post[v]:
			kind = "back"
		}
		fmt.Printf("  edge %d->%d: %s\n", u, v, kind)
	}
}

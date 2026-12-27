// Strong components in one depth-first search: Tarjan's algorithm with low values
// (Erickson, Algorithms, Section 6.6).
// Usage: go run main.go   -- runs on a built-in directed graph.
package main

import (
	"fmt"
	"sort"
	"strconv"
	"strings"
)

const N = 8

var edges = [][2]int{{0, 1}, {1, 2}, {2, 0}, {2, 3}, {3, 4}, {4, 5}, {5, 3}, {6, 5}, {6, 7}, {7, 6}}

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
	}
	pre := make([]int, N)
	low := make([]int, N)
	onStack := make([]bool, N)
	var stack []int
	var comps [][]int
	clock := 0
	var dfs func(v int)
	dfs = func(v int) {
		clock++
		pre[v], low[v] = clock, clock
		stack = append(stack, v)
		onStack[v] = true
		for _, w := range adj[v] {
			if pre[w] == 0 {
				dfs(w)
				if low[w] < low[v] {
					low[v] = low[w]
				}
			} else if onStack[w] && pre[w] < low[v] { // w's component is not finished yet
				low[v] = pre[w]
			}
		}
		if low[v] == pre[v] { // v is the root of a strong component
			var comp []int
			for {
				w := stack[len(stack)-1]
				stack = stack[:len(stack)-1]
				onStack[w] = false
				comp = append(comp, w)
				if w == v {
					break
				}
			}
			sort.Ints(comp)
			comps = append(comps, comp)
		}
	}
	for v := 0; v < N; v++ {
		if pre[v] == 0 {
			dfs(v)
		}
	}
	fmt.Println("Strong components (Tarjan)")
	fmt.Printf("pre %s\n", format(pre))
	fmt.Printf("low %s\n", format(low))
	fmt.Printf("%d components, found sink-first:\n", len(comps))
	for i, c := range comps {
		fmt.Printf("  C%d: %s\n", i, format(c))
	}
}

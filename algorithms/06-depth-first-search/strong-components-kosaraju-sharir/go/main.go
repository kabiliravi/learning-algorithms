// Strong components in linear time: Kosaraju and Sharir's two-pass algorithm
// (Erickson, Algorithms, Sections 6.5-6.6).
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
	radj := make([][]int, N)
	for _, e := range edges {
		adj[e[0]] = append(adj[e[0]], e[1])
		radj[e[1]] = append(radj[e[1]], e[0])
	}
	seen := make([]bool, N)
	var stack []int
	var dfsRev func(v int) // pass 1: DFS of rev(G), pushing vertices in postorder
	dfsRev = func(v int) {
		seen[v] = true
		for _, w := range radj[v] {
			if !seen[w] {
				dfsRev(w)
			}
		}
		stack = append(stack, v)
	}
	for v := 0; v < N; v++ {
		if !seen[v] {
			dfsRev(v)
		}
	}
	root := make([]int, N)
	for i := range root {
		root[i] = -1
	}
	var comps [][]int
	var label func(v, r int, comp *[]int)
	label = func(v, r int, comp *[]int) {
		root[v] = r
		*comp = append(*comp, v)
		for _, w := range adj[v] {
			if root[w] == -1 {
				label(w, r, comp)
			}
		}
	}
	for len(stack) > 0 { // pass 2: each search in G peels off one sink component
		v := stack[len(stack)-1]
		stack = stack[:len(stack)-1]
		if root[v] == -1 {
			var comp []int
			label(v, v, &comp)
			sort.Ints(comp)
			comps = append(comps, comp)
		}
	}
	cid := make([]int, N)
	for i, c := range comps {
		for _, v := range c {
			cid[v] = i
		}
	}
	fmt.Println("Strong components (Kosaraju-Sharir)")
	fmt.Printf("%d components, found sink-first:\n", len(comps))
	for i, c := range comps {
		fmt.Printf("  C%d: %s\n", i, format(c))
	}
	fmt.Printf("root label of each vertex: %s\n", format(root))
	set := map[[2]int]bool{}
	var dag [][2]int
	for _, e := range edges {
		k := [2]int{cid[e[0]], cid[e[1]]}
		if k[0] != k[1] && !set[k] {
			set[k] = true
			dag = append(dag, k)
		}
	}
	sort.Slice(dag, func(a, b int) bool { return dag[a][0] < dag[b][0] || (dag[a][0] == dag[b][0] && dag[a][1] < dag[b][1]) })
	var parts []string
	for _, k := range dag {
		parts = append(parts, fmt.Sprintf("C%d->C%d", k[0], k[1]))
	}
	fmt.Println("condensation DAG edges: " + strings.Join(parts, ", "))
}

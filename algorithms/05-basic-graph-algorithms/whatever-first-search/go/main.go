// Whatever-first search with three kinds of bag: stack (depth-first-ish), queue
// (breadth-first) and priority queue (best-first) (Erickson, Algorithms, Sections 5.5-5.6).
// Usage: go run main.go [S]   -- start vertex (default 0).
package main

import (
	"fmt"
	"os"
	"sort"
	"strconv"
	"strings"
)

const N = 7

var edges = [][3]int{{0, 1, 4}, {0, 2, 1}, {1, 2, 2}, {1, 3, 5}, {2, 3, 8}, {2, 4, 10}, {3, 4, 2}, {3, 5, 6}, {4, 5, 3}, {5, 6, 1}}

type item struct{ p, v, w int }

func less(a, b item) bool {
	if a.w != b.w {
		return a.w < b.w
	}
	if a.v != b.v {
		return a.v < b.v
	}
	return a.p < b.p
}

// wfs puts (parent, vertex, weight) triples into the bag; a vertex is marked when taken out.
func wfs(adj [][][2]int, s int, kind string) ([]int, []int, []int, int, int) {
	bag := []item{{-1, s, 0}}
	marked := make([]bool, N)
	parent := make([]int, N)
	depth := make([]int, N)
	for i := range parent {
		parent[i] = -1
	}
	var order []int
	inserts, treeWeight := 1, 0
	for len(bag) > 0 {
		var it item
		switch kind {
		case "stack":
			it, bag = bag[len(bag)-1], bag[:len(bag)-1]
		case "queue":
			it, bag = bag[0], bag[1:]
		default:
			k := 0
			for i := 1; i < len(bag); i++ {
				if less(bag[i], bag[k]) {
					k = i
				}
			}
			it = bag[k]
			bag = append(bag[:k], bag[k+1:]...)
		}
		if !marked[it.v] {
			marked[it.v] = true
			parent[it.v] = it.p
			if it.p >= 0 {
				depth[it.v] = depth[it.p] + 1
			}
			treeWeight += it.w
			order = append(order, it.v)
			for _, e := range adj[it.v] {
				bag = append(bag, item{it.v, e[0], e[1]})
				inserts++
			}
		}
	}
	return order, parent, depth, inserts, treeWeight
}

func format(a []int) string {
	s := make([]string, len(a))
	for i, v := range a {
		s[i] = strconv.Itoa(v)
	}
	return "[" + strings.Join(s, ", ") + "]"
}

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
	for _, l := range adj {
		sort.Slice(l, func(a, b int) bool { return l[a][0] < l[b][0] })
	}
	fmt.Printf("Whatever-first search from %d (V=%d, E=%d)\n", s, N, len(edges))
	for _, kind := range []string{"stack", "queue", "priority"} {
		order, parent, depth, inserts, tw := wfs(adj, s, kind)
		fmt.Printf("%8s bag: visit order %s\n", kind, format(order))
		fmt.Printf("          parents %s, %d bag insertions\n", format(parent), inserts)
		if kind == "queue" {
			fmt.Printf("          depths (fewest edges from %d) %s\n", s, format(depth))
		}
		if kind == "priority" {
			fmt.Printf("          tree weight %d (best-first by edge weight is Jarnik/Prim)\n", tw)
		}
	}
}

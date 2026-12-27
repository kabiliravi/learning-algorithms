// Kruskal's minimum spanning tree algorithm with union-find (Erickson, Algorithms, Section 7.5).
// Usage: go run main.go   -- runs on a built-in weighted undirected graph.
// Ties between equal weights are broken by edge index, which makes all weights distinct.
package main

import (
	"fmt"
	"sort"
)

const N = 7

var edges = [][3]int{{0, 1, 4}, {0, 2, 1}, {1, 2, 2}, {1, 3, 5}, {2, 3, 8}, {2, 4, 10}, {3, 4, 2}, {3, 5, 6}, {4, 5, 3}, {5, 6, 1}}
var parent, rank [N]int

func find(x int) int {
	for parent[x] != x {
		parent[x] = parent[parent[x]] // path halving
		x = parent[x]
	}
	return x
}

func main() {
	for i := range parent {
		parent[i] = i
	}
	order := make([]int, len(edges))
	for i := range order {
		order[i] = i
	}
	sort.SliceStable(order, func(a, b int) bool { return edges[order[a]][2] < edges[order[b]][2] })
	fmt.Printf("Kruskal on V=%d, E=%d; edges in sorted order:\n", N, len(edges))
	total, count := 0, 0
	for _, i := range order {
		u, v, w := edges[i][0], edges[i][1], edges[i][2]
		ru, rv := find(u), find(v)
		if ru == rv {
			fmt.Printf("  (%d,%d) w=%2d: useless (both ends in one component)\n", u, v, w)
			continue
		}
		if rank[ru] < rank[rv] { // union by rank
			ru, rv = rv, ru
		}
		parent[rv] = ru
		if rank[ru] == rank[rv] {
			rank[ru]++
		}
		count++
		total += w
		fmt.Printf("  (%d,%d) w=%2d: safe -> add\n", u, v, w)
	}
	fmt.Printf("MST has %d edges, total weight %d\n", count, total)
}

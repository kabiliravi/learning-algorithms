// Edmonds-Karp maximum flow: always augment along a shortest (fewest-edges) residual path,
// found by breadth-first search (Erickson, Algorithms, Section 10.6).
// Usage: go run main.go   -- runs on a built-in flow network, s = 0, t = 5.
// At most O(VE) augmentations, so O(VE^2) time overall, independent of the capacities.
package main

import (
	"fmt"
	"strconv"
	"strings"
)

const N, S, T = 6, 0, 5

var edges = [][3]int{{0, 1, 16}, {0, 2, 13}, {1, 2, 10}, {2, 1, 4}, {1, 3, 12}, {3, 2, 9}, {2, 4, 14}, {4, 3, 7}, {3, 5, 20}, {4, 5, 4}}
var res [N][N]int

func bfsPath() []int {
	parent := make([]int, N)
	for i := range parent {
		parent[i] = -1
	}
	parent[S] = S
	queue := []int{S}
	for h := 0; h < len(queue); h++ {
		u := queue[h]
		for v := 0; v < N; v++ {
			if res[u][v] > 0 && parent[v] == -1 {
				parent[v] = u
				queue = append(queue, v)
			}
		}
	}
	if parent[T] == -1 {
		return nil
	}
	path := []int{T}
	for path[0] != S {
		path = append([]int{parent[path[0]]}, path...)
	}
	return path
}

func main() {
	for _, e := range edges {
		res[e[0]][e[1]] += e[2]
	}
	fmt.Printf("Edmonds-Karp on V=%d, E=%d, s=%d, t=%d\n", N, len(edges), S, T)
	total, rounds := 0, 0
	for path := bfsPath(); path != nil; path = bfsPath() {
		b := 1 << 60
		for i := 0; i+1 < len(path); i++ {
			if res[path[i]][path[i+1]] < b {
				b = res[path[i]][path[i+1]]
			}
		}
		for i := 0; i+1 < len(path); i++ {
			res[path[i]][path[i+1]] -= b
			res[path[i+1]][path[i]] += b
		}
		total += b
		rounds++
		ps := make([]string, len(path))
		for i, v := range path {
			ps[i] = strconv.Itoa(v)
		}
		fmt.Printf("  augmentation %d: %s (%d edges) by %d\n", rounds, strings.Join(ps, " -> "), len(path)-1, b)
	}
	fmt.Printf("maximum flow value %d after %d augmentations\n", total, rounds)
	var fl []string
	for _, e := range edges {
		f := e[2] - res[e[0]][e[1]]
		if f < 0 {
			f = 0
		}
		if f > e[2] {
			f = e[2]
		}
		fl = append(fl, fmt.Sprintf("%d->%d:%d/%d", e[0], e[1], f, e[2]))
	}
	fmt.Println("edge flows: " + strings.Join(fl, ", "))
}

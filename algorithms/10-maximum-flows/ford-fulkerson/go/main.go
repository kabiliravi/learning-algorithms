// Ford-Fulkerson maximum flow with depth-first augmenting paths, plus the minimum cut
// read off the final residual graph (Erickson, Algorithms, Sections 10.1-10.4).
// Usage: go run main.go   -- runs on a built-in flow network, s = 0, t = 5.
package main

import (
	"fmt"
	"strconv"
	"strings"
)

const N, S, T = 6, 0, 5

var edges = [][3]int{{0, 1, 16}, {0, 2, 13}, {1, 2, 10}, {2, 1, 4}, {1, 3, 12}, {3, 2, 9}, {2, 4, 14}, {4, 3, 7}, {3, 5, 20}, {4, 5, 4}}
var res [N][N]int // residual capacities

func dfsPath() []int { // any s->t path in the residual graph, neighbors tried in increasing order
	parent := make([]int, N)
	seen := make([]bool, N)
	var gofn func(u int) bool
	gofn = func(u int) bool {
		seen[u] = true
		if u == T {
			return true
		}
		for v := 0; v < N; v++ {
			if res[u][v] > 0 && !seen[v] {
				parent[v] = u
				if gofn(v) {
					return true
				}
			}
		}
		return false
	}
	if !gofn(S) {
		return nil
	}
	path := []int{T}
	for path[0] != S {
		path = append([]int{parent[path[0]]}, path...)
	}
	return path
}

func join(a []int, sep string) string {
	s := make([]string, len(a))
	for i, v := range a {
		s[i] = strconv.Itoa(v)
	}
	return strings.Join(s, sep)
}

func main() {
	for _, e := range edges {
		res[e[0]][e[1]] += e[2]
	}
	fmt.Printf("Ford-Fulkerson on V=%d, E=%d, s=%d, t=%d\n", N, len(edges), S, T)
	total := 0
	for path := dfsPath(); path != nil; path = dfsPath() {
		b := 1 << 60
		for i := 0; i+1 < len(path); i++ { // bottleneck
			if res[path[i]][path[i+1]] < b {
				b = res[path[i]][path[i+1]]
			}
		}
		for i := 0; i+1 < len(path); i++ {
			res[path[i]][path[i+1]] -= b
			res[path[i+1]][path[i]] += b
		}
		total += b
		fmt.Printf("  augment %s by %d (flow now %d)\n", join(path, " -> "), b, total)
	}
	fmt.Printf("maximum flow value |f*| = %d\n", total)
	reach := make([]bool, N) // S side = reachable from s in the residual graph
	reach[S] = true
	stack := []int{S}
	for len(stack) > 0 {
		u := stack[len(stack)-1]
		stack = stack[:len(stack)-1]
		for v := 0; v < N; v++ {
			if res[u][v] > 0 && !reach[v] {
				reach[v] = true
				stack = append(stack, v)
			}
		}
	}
	var sideS, sideT []int
	for v := 0; v < N; v++ {
		if reach[v] {
			sideS = append(sideS, v)
		} else {
			sideT = append(sideT, v)
		}
	}
	var cut []string
	capSum := 0
	for _, e := range edges {
		if reach[e[0]] && !reach[e[1]] {
			cut = append(cut, fmt.Sprintf("%d->%d (cap %d)", e[0], e[1], e[2]))
			capSum += e[2]
		}
	}
	fmt.Printf("minimum cut: S = [%s], T = [%s]\n", join(sideS, ", "), join(sideT, ", "))
	fmt.Println("  cut edges: " + strings.Join(cut, ", "))
	fmt.Printf("  cut capacity ||S,T|| = %d\n", capSum)
}

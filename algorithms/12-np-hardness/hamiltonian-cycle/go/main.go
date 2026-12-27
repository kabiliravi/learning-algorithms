// Hamiltonian cycle by backtracking (Erickson, Algorithms, Section 12.11).
// Usage: go run main.go   -- searches two built-in graphs.
// Extends a path from vertex 0, trying neighbors in increasing order, and counts recursive calls.
package main

import (
	"fmt"
	"sort"
	"strconv"
	"strings"
)

type graph struct {
	name  string
	n     int
	edges [][2]int
}

func hamiltonianCycle(n int, edges [][2]int) ([]int, int) {
	adj := make([][]int, n)
	for _, e := range edges {
		adj[e[0]] = append(adj[e[0]], e[1])
		adj[e[1]] = append(adj[e[1]], e[0])
	}
	for _, a := range adj {
		sort.Ints(a)
	}
	path := []int{0}
	used := make([]bool, n)
	used[0] = true
	calls := 0
	var extend func() bool
	extend = func() bool {
		calls++
		u := path[len(path)-1]
		if len(path) == n { // close the cycle
			for _, v := range adj[u] {
				if v == 0 {
					return true
				}
			}
			return false
		}
		for _, v := range adj[u] {
			if used[v] {
				continue
			}
			used[v] = true
			path = append(path, v)
			if extend() {
				return true
			}
			path = path[:len(path)-1]
			used[v] = false
		}
		return false
	}
	if extend() {
		return append(path, 0), calls
	}
	return nil, calls
}

func main() {
	graphs := []graph{
		{"cube Q3", 8, [][2]int{{0, 1}, {1, 3}, {3, 2}, {2, 0}, {4, 5}, {5, 7}, {7, 6}, {6, 4}, {0, 4}, {1, 5}, {2, 6}, {3, 7}}},
		{"Petersen graph", 10, [][2]int{{0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 0}, {0, 5}, {1, 6}, {2, 7}, {3, 8}, {4, 9}, {5, 7}, {7, 9}, {9, 6}, {6, 8}, {8, 5}}},
	}
	for _, g := range graphs {
		cycle, calls := hamiltonianCycle(g.n, g.edges)
		if cycle == nil {
			fmt.Printf("%s: no Hamiltonian cycle (%d recursive calls)\n", g.name, calls)
			continue
		}
		s := make([]string, len(cycle))
		for i, v := range cycle {
			s[i] = strconv.Itoa(v)
		}
		fmt.Printf("%s: Hamiltonian cycle %s (%d recursive calls)\n", g.name, strings.Join(s, " -> "), calls)
	}
}

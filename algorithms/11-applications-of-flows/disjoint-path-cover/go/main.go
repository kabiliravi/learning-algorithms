// Minimum disjoint path cover of a DAG via bipartite matching (Erickson, Algorithms, Section 11.5).
// Usage: go run main.go   -- covers a built-in DAG with as few vertex-disjoint paths as possible.
// Split every vertex into v_out (left) and v_in (right); #paths = V - |max matching|.
package main

import (
	"fmt"
	"strconv"
	"strings"
)

const N = 8

var edges = [][2]int{{0, 1}, {0, 2}, {1, 3}, {2, 3}, {3, 4}, {2, 5}, {5, 6}, {4, 7}, {6, 7}, {1, 5}}

func matrix(n int) [][]int {
	m := make([][]int, n)
	for i := range m {
		m[i] = make([]int, n)
	}
	return m
}

// maxFlow runs Edmonds-Karp on a capacity matrix; cap becomes the residual matrix.
func maxFlow(cap [][]int, s, t int) int {
	n, total := len(cap), 0
	for {
		parent := make([]int, n)
		for i := range parent {
			parent[i] = -1
		}
		parent[s] = s
		queue := []int{s}
		for h := 0; h < len(queue); h++ {
			u := queue[h]
			for v := 0; v < n; v++ {
				if cap[u][v] > 0 && parent[v] == -1 {
					parent[v] = u
					queue = append(queue, v)
				}
			}
		}
		if parent[t] == -1 {
			return total
		}
		b := 1 << 60
		for v := t; v != s; v = parent[v] {
			if cap[parent[v]][v] < b {
				b = cap[parent[v]][v]
			}
		}
		for v := t; v != s; v = parent[v] {
			cap[parent[v]][v] -= b
			cap[v][parent[v]] += b
		}
		total += b
	}
}

// reachable returns the vertices reachable from s in the residual graph (source side of a min cut).
func reachable(cap [][]int, s int) []bool {
	reach := make([]bool, len(cap))
	reach[s] = true
	stack := []int{s}
	for len(stack) > 0 {
		u := stack[len(stack)-1]
		stack = stack[:len(stack)-1]
		for v := range cap {
			if cap[u][v] > 0 && !reach[v] {
				reach[v] = true
				stack = append(stack, v)
			}
		}
	}
	return reach
}

// walk follows one unit of flow from "from" to "to", consuming it.
func walk(flow [][]int, from, to int) []int {
	path := []int{from}
	for u := from; u != to; {
		v := 0
		for flow[u][v] <= 0 {
			v++
		}
		flow[u][v]--
		path = append(path, v)
		u = v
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
	n := 2*N + 2
	s, t := 2*N, 2*N+1 // v_out = v, v_in = N + v
	cap := matrix(n)
	for v := 0; v < N; v++ {
		cap[s][v] = 1
		cap[N+v][t] = 1
	}
	for _, e := range edges {
		cap[e[0]][N+e[1]] = 1
	}
	m := maxFlow(cap, s, t)
	succ := make([]int, N)
	hasPred := make([]bool, N)
	for i := range succ {
		succ[i] = -1
	}
	for _, e := range edges {
		if cap[e[0]][N+e[1]] == 0 { // matched edge: v follows u on a path
			succ[e[0]] = e[1]
			hasPred[e[1]] = true
		}
	}
	fmt.Printf("Disjoint path cover of a DAG with V=%d, E=%d\n", N, len(edges))
	fmt.Printf("maximum matching = %d, so minimum number of paths = V - %d = %d\n", m, m, N-m)
	for v := 0; v < N; v++ {
		if hasPred[v] {
			continue
		}
		path := []int{v}
		for succ[path[len(path)-1]] != -1 {
			path = append(path, succ[path[len(path)-1]])
		}
		fmt.Printf("  %s\n", join(path, " -> "))
	}
}

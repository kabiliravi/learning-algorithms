// Vertex-disjoint paths by splitting every vertex into v_in -> v_out with capacity 1
// (Erickson, Algorithms, Section 11.2).
// Usage: go run main.go   -- compares edge-disjoint and vertex-disjoint s->t paths in a built-in graph.
package main

import (
	"fmt"
	"strconv"
	"strings"
)

const N, S, T = 8, 0, 7

var edges = [][2]int{{0, 1}, {0, 2}, {0, 3}, {1, 4}, {2, 4}, {3, 5}, {4, 5}, {4, 6}, {5, 7}, {6, 7}, {4, 7}}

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
	cap := matrix(N)
	for _, e := range edges {
		cap[e[0]][e[1]] = 1
	}
	edgeK := maxFlow(cap, S, T)
	// Split: v_in = v, v_out = v + N. Edge u->v becomes u_out -> v_in; s and t are not limited.
	big := len(edges) + 1
	cap = matrix(2 * N)
	for v := 0; v < N; v++ {
		cap[v][v+N] = 1
		if v == S || v == T {
			cap[v][v+N] = big
		}
	}
	for _, e := range edges {
		cap[e[0]+N][e[1]] = 1
	}
	vertK := maxFlow(cap, S, T+N)
	fmt.Printf("Disjoint paths from %d to %d (V=%d, E=%d)\n", S, T, N, len(edges))
	fmt.Printf("edge-disjoint paths:   %d\n", edgeK)
	fmt.Printf("vertex-disjoint paths: %d (split graph has %d vertices)\n", vertK, 2*N)
	flow := matrix(N)
	for _, e := range edges {
		if cap[e[0]+N][e[1]] == 0 { // u_out -> v_in is used iff its residual is 0
			flow[e[0]][e[1]] = 1
		}
	}
	for i := 0; i < vertK; i++ {
		fmt.Printf("  %s\n", join(walk(flow, S, T), " -> "))
	}
}

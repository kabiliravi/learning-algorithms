// Project selection (maximum-weight closure) via minimum cut (Erickson, Algorithms, Section 11.7).
// Usage: go run main.go   -- picks the most profitable set of projects closed under prerequisites.
// Network: s -> p (profit) if profit > 0, p -> t (cost) if profit < 0, i -> j (inf) if i needs j.
package main

import (
	"fmt"
	"strconv"
	"strings"
)

var names = []string{"app", "website", "servers", "design", "database", "api", "ads", "license"}
var profit = []int{8, 6, -4, -3, -5, 2, 1, -3}
var needs = [][2]int{{0, 2}, {0, 3}, {1, 3}, {1, 4}, {5, 4}, {6, 7}} // (i, j): doing i requires doing j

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
	k := len(names)
	s, t, n := k, k+1, k+2
	big, positive := 1, 0
	cap := matrix(n)
	for i, p := range profit {
		if p > 0 {
			cap[s][i] = p
			big += p
			positive += p
		} else if p < 0 {
			cap[i][t] = -p
			big -= p
		}
	}
	for _, e := range needs {
		cap[e[0]][e[1]] = big
	}
	cut := maxFlow(cap, s, t)
	reach := reachable(cap, s)
	var items, deps, chosen []string
	total := 0
	for i := 0; i < k; i++ {
		items = append(items, fmt.Sprintf("%s(%+d)", names[i], profit[i]))
		if reach[i] {
			chosen = append(chosen, names[i])
			total += profit[i]
		}
	}
	for _, e := range needs {
		deps = append(deps, names[e[0]]+" needs "+names[e[1]])
	}
	if len(chosen) == 0 {
		chosen = []string{"none"}
	}
	fmt.Println("Project selection")
	fmt.Println("  " + strings.Join(items, ", "))
	fmt.Println("  prerequisites: " + strings.Join(deps, ", "))
	fmt.Printf("positive profit %d - min cut %d = best profit %d\n", positive, cut, positive-cut)
	fmt.Printf("chosen projects: %s (profit %d)\n", strings.Join(chosen, ", "), total)
}

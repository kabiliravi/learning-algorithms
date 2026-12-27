// Baseball elimination via maximum flow (Erickson, Algorithms, Section 11.6).
// Usage: go run main.go   -- tests every team of a built-in division for elimination.
// Network: s -> game{i,j} (g_ij) -> i, j (inf); team i -> t (W[x] + R[x] - W[i]).
package main

import (
	"fmt"
	"strconv"
	"strings"
)

var teams = []string{"NewYork", "Baltimore", "Boston", "Toronto", "Detroit"}
var wins = []int{75, 71, 69, 63, 49}
var left = []int{28, 28, 27, 27, 27}
var games = [][]int{{0, 3, 8, 7, 3}, {3, 0, 2, 7, 7}, {8, 2, 0, 0, 3}, {7, 7, 0, 0, 3}, {3, 7, 3, 3, 0}}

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

func check(x int) {
	k := len(teams)
	best := wins[x] + left[x]
	for i := 0; i < k; i++ {
		if wins[i] > best {
			fmt.Printf("  %-9s eliminated trivially: %s already has %d > %d wins\n", teams[x], teams[i], wins[i], best)
			return
		}
	}
	var others []int
	for i := 0; i < k; i++ {
		if i != x {
			others = append(others, i)
		}
	}
	var pairs [][2]int
	for a, i := range others {
		for _, j := range others[a+1:] {
			if games[i][j] > 0 {
				pairs = append(pairs, [2]int{i, j})
			}
		}
	}
	n := 2 + len(pairs) + k
	s, t := 0, n-1
	team := func(i int) int { return 1 + len(pairs) + i }
	big := 1
	for _, l := range left {
		big += l
	}
	cap := matrix(n)
	needed := 0
	for g, pr := range pairs {
		cap[s][1+g] = games[pr[0]][pr[1]]
		cap[1+g][team(pr[0])] = big
		cap[1+g][team(pr[1])] = big
		needed += games[pr[0]][pr[1]]
	}
	for _, i := range others {
		cap[team(i)][t] = best - wins[i]
	}
	flow := maxFlow(cap, s, t)
	if flow == needed {
		fmt.Printf("  %-9s can still win (max %d wins; all %d other games fit)\n", teams[x], best, needed)
		return
	}
	reach := reachable(cap, s) // certificate: teams on the source side of the minimum cut
	var group []int
	var names []string
	w := 0
	for _, i := range others {
		if reach[team(i)] {
			group = append(group, i)
			names = append(names, teams[i])
			w += wins[i]
		}
	}
	g := 0
	for a, i := range group {
		for _, j := range group[a+1:] {
			g += games[i][j]
		}
	}
	fmt.Printf("  %-9s eliminated (max %d wins; flow %d < %d games)\n", teams[x], best, flow, needed)
	fmt.Printf("            certificate {%s}: %d wins + %d games = %d > %d x %d = %d\n", strings.Join(names, ", "), w, g, w+g, len(group), best, len(group)*best)
}

func main() {
	fmt.Println("Baseball elimination")
	for x := range teams {
		check(x)
	}
}

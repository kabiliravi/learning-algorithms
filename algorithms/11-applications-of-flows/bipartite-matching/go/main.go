// Maximum bipartite matching via maximum flow (Erickson, Algorithms, Section 11.3).
// Usage: go run main.go   -- matches workers to jobs they are qualified for.
// Network: s -> each worker (cap 1), worker -> qualified job (cap 1), each job -> t (cap 1).
package main

import (
	"fmt"
	"strconv"
	"strings"
)

var workers = []string{"Ana", "Ben", "Cai", "Dee"}
var jobs = []string{"cook", "driver", "medic", "pilot"}
var canDo = [][2]int{{0, 0}, {0, 1}, {1, 0}, {2, 0}, {2, 1}, {3, 2}, {3, 3}}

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
	nl, nr := len(workers), len(jobs)
	n := nl + nr + 2
	s, t := 0, n-1 // workers are 1..nl, jobs are nl+1..nl+nr
	cap := matrix(n)
	for i := 0; i < nl; i++ {
		cap[s][1+i] = 1
	}
	for j := 0; j < nr; j++ {
		cap[1+nl+j][t] = 1
	}
	for _, e := range canDo {
		cap[1+e[0]][1+nl+e[1]] = 1
	}
	size := maxFlow(cap, s, t)
	fmt.Printf("Bipartite matching: %d workers, %d jobs, %d qualifications\n", nl, nr, len(canDo))
	fmt.Printf("maximum matching size = %d\n", size)
	for _, e := range canDo {
		if cap[1+e[0]][1+nl+e[1]] == 0 {
			fmt.Printf("  %s -> %s\n", workers[e[0]], jobs[e[1]])
		}
	}
	var unmatched []string
	for i := 0; i < nl; i++ {
		if cap[s][1+i] == 1 {
			unmatched = append(unmatched, workers[i])
		}
	}
	if len(unmatched) == 0 {
		unmatched = []string{"none"}
	}
	fmt.Printf("unmatched workers: %s\n", strings.Join(unmatched, ", "))
	// Certificate from the minimum cut: reachable workers A have neighborhood N(A) = reachable jobs.
	reach := reachable(cap, s)
	var a, na []string
	for i := 0; i < nl; i++ {
		if reach[1+i] {
			a = append(a, workers[i])
		}
	}
	for j := 0; j < nr; j++ {
		if reach[1+nl+j] {
			na = append(na, jobs[j])
		}
	}
	if len(a) > len(na) {
		fmt.Printf("Hall violation: {%s} can only do {%s}, so no perfect matching exists\n", strings.Join(a, ", "), strings.Join(na, ", "))
	} else {
		fmt.Println("the matching is perfect")
	}
}

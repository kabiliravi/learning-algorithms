// Tuple selection: exam scheduling with classes, rooms, time slots, and proctors as a
// layered flow network (Erickson, Algorithms, Section 11.4).
// Usage: go run main.go   -- schedules a built-in instance.
// Layers: s -> class (1) -> big-enough room (1) -> (room, slot) (1) -> (available proctor, slot) (1)
// -> proctor (1 per slot) -> t (LOAD).
package main

import (
	"fmt"
	"strconv"
	"strings"
)

var enroll = []int{30, 60, 45, 20}
var roomCap = []int{50, 70, 25}
var avail = [][]int{{0}, {0, 1}, {1}}

const SLOTS, LOAD = 2, 2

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
	c, r, p := len(enroll), len(roomCap), len(avail)
	cls := func(i int) int { return 1 + i }
	room := func(j int) int { return 1 + c + j }
	rs := func(j, k int) int { return 1 + c + r + j*SLOTS + k }
	ps := func(q, k int) int { return 1 + c + r + r*SLOTS + q*SLOTS + k }
	proc := func(q int) int { return 1 + c + r + r*SLOTS + p*SLOTS + q }
	n := 1 + c + r + r*SLOTS + p*SLOTS + p + 1
	s, t := 0, n-1
	cap := matrix(n)
	for i := 0; i < c; i++ {
		cap[s][cls(i)] = 1
		for j := 0; j < r; j++ {
			if roomCap[j] >= enroll[i] {
				cap[cls(i)][room(j)] = 1
			}
		}
	}
	for j := 0; j < r; j++ {
		for k := 0; k < SLOTS; k++ {
			cap[room(j)][rs(j, k)] = 1 // room j hosts one exam per slot
			for q := 0; q < p; q++ {
				for _, a := range avail[q] {
					if a == k {
						cap[rs(j, k)][ps(q, k)] = 1
					}
				}
			}
		}
	}
	for q := 0; q < p; q++ {
		for k := 0; k < SLOTS; k++ {
			cap[ps(q, k)][proc(q)] = 1 // proctor q works one exam per slot
		}
		cap[proc(q)][t] = LOAD
	}
	orig := matrix(n)
	for u := range cap {
		copy(orig[u], cap[u])
	}
	scheduled := maxFlow(cap, s, t)
	flow := matrix(n)
	for u := 0; u < n; u++ {
		for v := 0; v < n; v++ {
			if orig[u][v]-cap[u][v] > 0 {
				flow[u][v] = orig[u][v] - cap[u][v]
			}
		}
	}
	fmt.Printf("Exam scheduling: %d classes, %d rooms, %d slots, %d proctors (load <= %d)\n", c, r, SLOTS, p, LOAD)
	fmt.Printf("exams scheduled = max flow = %d of %d\n", scheduled, c)
	for i := 0; i < c; i++ {
		if flow[s][cls(i)] == 0 {
			fmt.Printf("  class %d (%d students): cannot be scheduled\n", i, enroll[i])
			continue
		}
		path := walk(flow, cls(i), t)[1:] // follow this class's unit of flow
		j := path[0] - room(0)
		k := (path[1] - rs(0, 0)) % SLOTS
		q := (path[2] - ps(0, 0)) / SLOTS
		fmt.Printf("  class %d (%d students): room %d (%d seats), slot %d, proctor %d\n", i, enroll[i], j, roomCap[j], k, q)
	}
}

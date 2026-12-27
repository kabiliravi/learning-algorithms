// Boruvka's minimum spanning tree algorithm (Erickson, Algorithms, Section 7.3).
// Usage: go run main.go   -- runs on a built-in weighted undirected graph.
// Each round, every component adds its lightest outgoing (safe) edge; the number of
// components at least halves, so there are at most ceil(log2 V) rounds. Ties: edge index.
package main

import (
	"fmt"
	"strconv"
	"strings"
)

const N = 7

var edges = [][3]int{{0, 1, 4}, {0, 2, 1}, {1, 2, 2}, {1, 3, 5}, {2, 3, 8}, {2, 4, 10}, {3, 4, 2}, {3, 5, 6}, {4, 5, 3}, {5, 6, 1}}

func less(i, j int) bool {
	return edges[i][2] < edges[j][2] || (edges[i][2] == edges[j][2] && i < j)
}

func labelComponents(treeAdj [][]int) ([]int, int) { // COUNTANDLABEL over the forest F
	comp := make([]int, N)
	for i := range comp {
		comp[i] = -1
	}
	count := 0
	for s := 0; s < N; s++ {
		if comp[s] != -1 {
			continue
		}
		stack := []int{s}
		comp[s] = count
		for len(stack) > 0 {
			v := stack[len(stack)-1]
			stack = stack[:len(stack)-1]
			for _, w := range treeAdj[v] {
				if comp[w] == -1 {
					comp[w] = count
					stack = append(stack, w)
				}
			}
		}
		count++
	}
	return comp, count
}

func main() {
	treeAdj := make([][]int, N)
	inF := make([]bool, len(edges))
	total, rounds := 0, 0
	fmt.Printf("Boruvka on V=%d, E=%d\n", N, len(edges))
	for {
		comp, count := labelComponents(treeAdj)
		if count == 1 {
			break
		}
		rounds++
		safe := make([]int, count) // lightest edge leaving each component
		for c := range safe {
			safe[c] = -1
		}
		for i, e := range edges {
			cu, cv := comp[e[0]], comp[e[1]]
			if cu == cv {
				continue
			}
			if safe[cu] == -1 || less(i, safe[cu]) {
				safe[cu] = i
			}
			if safe[cv] == -1 || less(i, safe[cv]) {
				safe[cv] = i
			}
		}
		var added []string
		for c := 0; c < count; c++ {
			i := safe[c]
			if i != -1 && !inF[i] {
				inF[i] = true
				u, v, w := edges[i][0], edges[i][1], edges[i][2]
				treeAdj[u] = append(treeAdj[u], v)
				treeAdj[v] = append(treeAdj[v], u)
				total += w
				added = append(added, fmt.Sprintf("(%d,%d) w=%d", u, v, w))
			}
		}
		cs := make([]string, N)
		for i, c := range comp {
			cs[i] = strconv.Itoa(c)
		}
		fmt.Printf("  round %d: %d components [%s]\n", rounds, count, strings.Join(cs, ", "))
		fmt.Printf("    safe edges added: %s\n", strings.Join(added, ", "))
	}
	fmt.Printf("MST total weight %d after %d rounds\n", total, rounds)
}

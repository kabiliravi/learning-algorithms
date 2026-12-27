// Independent set, clique, and vertex cover are the same problem in disguise
// (Erickson, Algorithms, Section 12.9).
// Usage: go run main.go   -- brute-forces all three on a built-in graph.
// S is independent in G <=> S is a clique in the complement <=> V \ S is a vertex cover of G.
package main

import (
	"fmt"
	"math/bits"
	"strconv"
	"strings"
)

const N = 7

var edges = [][2]int{{0, 1}, {0, 2}, {1, 2}, {1, 3}, {2, 4}, {3, 4}, {3, 5}, {4, 6}, {5, 6}, {2, 3}}
var adj [N][N]bool

func size(m int) int { return bits.OnesCount(uint(m)) }

func allPairs(m int, want bool) bool { // every pair in m adjacent (want=true) or non-adjacent (want=false)
	for a := 0; a < N; a++ {
		for b := a + 1; b < N; b++ {
			if m>>a&1 == 1 && m>>b&1 == 1 && adj[a][b] != want {
				return false
			}
		}
	}
	return true
}

func cover(m int) bool {
	for _, e := range edges {
		if m>>e[0]&1 == 0 && m>>e[1]&1 == 0 {
			return false
		}
	}
	return true
}

func bestSubset(ok func(int) bool, maximize bool) int {
	best := -1
	for mask := 0; mask < 1<<N; mask++ {
		if ok(mask) && (best == -1 || (maximize && size(mask) > size(best)) || (!maximize && size(mask) < size(best))) {
			best = mask
		}
	}
	return best
}

func fmtSet(m int) string {
	var s []string
	for v := 0; v < N; v++ {
		if m>>v&1 == 1 {
			s = append(s, strconv.Itoa(v))
		}
	}
	return fmt.Sprintf("size %d [%s]", size(m), strings.Join(s, ", "))
}

func main() {
	for _, e := range edges {
		adj[e[0]][e[1]], adj[e[1]][e[0]] = true, true
	}
	independent := func(m int) bool { return allPairs(m, false) }
	clique := func(m int) bool { return allPairs(m, true) }
	fmt.Printf("graph G: V=%d, E=%d; complement has %d edges\n", N, len(edges), N*(N-1)/2-len(edges))
	i := bestSubset(independent, true)
	fmt.Printf("maximum independent set of G:   %s\n", fmtSet(i))
	fmt.Printf("maximum clique of complement:   %s\n", fmtSet(bestSubset(independent, true))) // = independent in G
	fmt.Printf("minimum vertex cover of G:      %s\n", fmtSet(bestSubset(cover, false)))
	comp := (1<<N - 1) ^ i
	yes := "no"
	if cover(comp) {
		yes = "yes"
	}
	fmt.Printf("V minus the independent set:    %s (is a cover: %s)\n", fmtSet(comp), yes)
	fmt.Printf("maximum clique of G itself:     %s\n", fmtSet(bestSubset(clique, true)))
}

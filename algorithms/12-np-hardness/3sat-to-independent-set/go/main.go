// The reduction 3SAT -> MaxIndependentSet (Erickson, Algorithms, Section 12.7).
// Usage: go run main.go   -- reduces a built-in 3CNF formula and solves the graph by brute force.
// One vertex per literal occurrence; a triangle per clause; an edge between every x and !x.
// The formula is satisfiable iff the graph has an independent set of size k = number of clauses.
package main

import (
	"fmt"
	"strings"
)

const nVars = 4

var clauses = [][]int{{1, 2, 3}, {2, -3, -4}, {-1, 3, 4}, {1, -2, -4}}

func lit(l int) string {
	if l > 0 {
		return fmt.Sprintf("x%d", l)
	}
	return fmt.Sprintf("!x%d", -l)
}

func abs(x int) int {
	if x < 0 {
		return -x
	}
	return x
}

func main() {
	k := len(clauses)
	var vc, vl []int // clause and literal of each vertex (vertex id = 3c + position)
	var cs []string
	for c, clause := range clauses {
		var ls []string
		for _, l := range clause {
			vc = append(vc, c)
			vl = append(vl, l)
			ls = append(ls, lit(l))
		}
		cs = append(cs, "("+strings.Join(ls, " | ")+")")
	}
	n := len(vc)
	adj := make([][]bool, n)
	for i := range adj {
		adj[i] = make([]bool, n)
	}
	edges := 0
	for a := 0; a < n; a++ {
		for b := a + 1; b < n; b++ {
			if vc[a] == vc[b] || vl[a] == -vl[b] {
				adj[a][b], adj[b][a] = true, true
				edges++
			}
		}
	}
	fmt.Println("3CNF formula: " + strings.Join(cs, " & "))
	fmt.Printf("graph: %d vertices (one per literal), %d edges, target k = %d\n", n, edges, k)
	best, bestMask := -1, 0
	for mask := 0; mask < 1<<n; mask++ { // brute-force MaxIndSet
		var members []int
		for v := 0; v < n; v++ {
			if mask>>v&1 == 1 {
				members = append(members, v)
			}
		}
		independent := true
		for i := 0; i < len(members) && independent; i++ {
			for j := i + 1; j < len(members); j++ {
				if adj[members[i]][members[j]] {
					independent = false
					break
				}
			}
		}
		if independent && len(members) > best {
			best, bestMask = len(members), mask
		}
	}
	var chosen []int
	var parts []string
	for v := 0; v < n; v++ {
		if bestMask>>v&1 == 1 {
			chosen = append(chosen, v)
			parts = append(parts, fmt.Sprintf("%s (clause %d)", lit(vl[v]), vc[v]))
		}
	}
	fmt.Printf("maximum independent set has size %d: %s\n", best, strings.Join(parts, ", "))
	if best < k {
		fmt.Println("size < k, so the formula is unsatisfiable")
		return
	}
	value := make([]int, nVars+1) // unmentioned variables: false
	for _, v := range chosen {
		if vl[v] > 0 {
			value[vl[v]] = 1
		} else {
			value[-vl[v]] = 0
		}
	}
	ok := true
	for _, c := range clauses {
		sat := false
		for _, l := range c {
			if (l > 0 && value[l] == 1) || (l < 0 && value[abs(l)] == 0) {
				sat = true
			}
		}
		ok = ok && sat
	}
	var as []string
	for i := 1; i <= nVars; i++ {
		as = append(as, fmt.Sprintf("x%d=%d", i, value[i]))
	}
	check := "NOT satisfied"
	if ok {
		check = "satisfied"
	}
	fmt.Printf("size = k, so the formula is satisfiable: %s (check: %s)\n", strings.Join(as, " "), check)
}

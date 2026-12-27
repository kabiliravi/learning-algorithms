// Satisfiability by brute force: try all 2^n assignments (Erickson, Algorithms, Sections 12.5-12.6).
// Usage: go run main.go   -- checks two built-in CNF formulas.
// Literals are +i for x_i and -i for NOT x_i. A satisfying assignment is an NP certificate.
package main

import (
	"fmt"
	"strings"
)

type formula struct {
	n       int
	clauses [][]int
}

func lit(l int) string {
	if l > 0 {
		return fmt.Sprintf("x%d", l)
	}
	return fmt.Sprintf("!x%d", -l)
}

func satisfies(bits []int, clauses [][]int) bool {
	for _, c := range clauses {
		ok := false
		for _, l := range c {
			want := 0
			if l > 0 {
				want = 1
			} else {
				l = -l
			}
			if bits[l] == want {
				ok = true
				break
			}
		}
		if !ok {
			return false
		}
	}
	return true
}

func main() {
	formulas := []formula{
		{4, [][]int{{1, -2, 3}, {-1, 2}, {2, 3, -4}, {-3, -1}, {4, -2}}},
		{2, [][]int{{1, 2}, {-1, 2}, {1, -2}, {-1, -2}}},
	}
	for _, f := range formulas {
		var cs []string
		for _, c := range f.clauses {
			var ls []string
			for _, l := range c {
				ls = append(ls, lit(l))
			}
			cs = append(cs, "("+strings.Join(ls, " | ")+")")
		}
		fmt.Printf("formula over %d variables: %s\n", f.n, strings.Join(cs, " & "))
		count := 0
		var first []int
		for mask := 0; mask < 1<<f.n; mask++ {
			bits := make([]int, f.n+1)
			for i := 1; i <= f.n; i++ {
				bits[i] = (mask >> (f.n - i)) & 1 // x1 is the high bit
			}
			if satisfies(bits, f.clauses) {
				count++
				if first == nil {
					first = bits
				}
			}
		}
		fmt.Printf("  %d of %d assignments satisfy it\n", count, 1<<f.n)
		if first == nil {
			fmt.Println("  UNSATISFIABLE")
		} else {
			var as []string
			for i := 1; i <= f.n; i++ {
				as = append(as, fmt.Sprintf("x%d=%d", i, first[i]))
			}
			fmt.Println("  first satisfying assignment: " + strings.Join(as, " "))
		}
	}
}

// Stable matching: the Gale-Shapley (Boston Pool) algorithm (Erickson, Algorithms, Section 4.5).
// Usage: go run main.go   -- runs built-in instances with doctors and hospitals proposing.
// Preferences are lists of indices, most preferred first.
package main

import (
	"fmt"
	"strings"
)

// galeShapley returns the proposer-optimal stable matching and the number of proposals.
func galeShapley(propPref, recvPref [][]int) ([]int, int) {
	n := len(propPref)
	rank := make([][]int, n) // rank[r][p]: position of p in r's list
	for r := range rank {
		rank[r] = make([]int, n)
		for pos, p := range recvPref[r] {
			rank[r][p] = pos
		}
	}
	next := make([]int, n)
	holder := make([]int, n)
	partner := make([]int, n)
	for i := 0; i < n; i++ {
		holder[i], partner[i] = -1, -1
	}
	proposals := 0
	for {
		p := -1
		for i := 0; i < n; i++ { // any free proposer works; take the lowest index
			if partner[i] == -1 {
				p = i
				break
			}
		}
		if p == -1 {
			break
		}
		r := propPref[p][next[p]]
		next[p]++
		proposals++
		if holder[r] == -1 {
			holder[r], partner[p] = p, r
		} else if rank[r][p] < rank[r][holder[r]] { // r trades up
			partner[holder[r]] = -1
			holder[r], partner[p] = p, r
		}
	}
	return partner, proposals
}

func indexOf(a []int, x int) int {
	for i, v := range a {
		if v == x {
			return i
		}
	}
	return -1
}

// isStable reports whether no doctor and hospital prefer each other to their partners.
func isStable(matchD []int, dPref, hPref [][]int) bool {
	matchH := make([]int, len(matchD))
	for d, h := range matchD {
		matchH[h] = d
	}
	for d := range matchD {
		for _, h := range dPref[d][:indexOf(dPref[d], matchD[d])] {
			if indexOf(hPref[h], d) < indexOf(hPref[h], matchH[h]) {
				return false
			}
		}
	}
	return true
}

func show(m []int, dn, hn string) string {
	parts := make([]string, len(m))
	for d, h := range m {
		parts[d] = fmt.Sprintf("%c-%c", dn[d], hn[h])
	}
	return strings.Join(parts, " ")
}

func yes(b bool) string {
	if b {
		return "yes"
	}
	return "no"
}

func main() {
	fmt.Println("Stable matching (Gale-Shapley)")
	type instance struct {
		dn, hn       string
		dPref, hPref [][]int
	}
	instances := []instance{
		{"ABCD", "WXYZ", [][]int{{0, 1, 2, 3}, {0, 2, 1, 3}, {1, 0, 3, 2}, {0, 3, 2, 1}}, [][]int{{3, 2, 1, 0}, {0, 1, 3, 2}, {1, 3, 0, 2}, {2, 0, 1, 3}}},
		{"ABC", "XYZ", [][]int{{0, 1, 2}, {1, 2, 0}, {2, 0, 1}}, [][]int{{1, 2, 0}, {2, 0, 1}, {0, 1, 2}}},
	}
	for _, in := range instances {
		fmt.Printf("doctors %s hospitals %s\n", in.dn, in.hn)
		m, k := galeShapley(in.dPref, in.hPref)
		fmt.Printf("  doctors propose:   %s (%d proposals, stable: %s)\n", show(m, in.dn, in.hn), k, yes(isStable(m, in.dPref, in.hPref)))
		mh, k2 := galeShapley(in.hPref, in.dPref)
		md := make([]int, len(mh))
		for h, d := range mh {
			md[d] = h
		}
		fmt.Printf("  hospitals propose: %s (%d proposals, stable: %s)\n", show(md, in.dn, in.hn), k2, yes(isStable(md, in.dPref, in.hPref)))
	}
}

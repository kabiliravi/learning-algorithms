// Optimal binary search trees by backtracking (Erickson, Algorithms, Section 2.8).
// Usage: go run main.go [F1 F2 ...]   -- access frequencies of keys 1..n in sorted order.
package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

var calls int

// optCost returns the minimum total cost sum f[x]*depth(x) of a BST on keys i..k (inclusive).
func optCost(f []int, i, k int) int {
	calls++
	if i > k {
		return 0
	}
	total := 0
	for x := i; x <= k; x++ {
		total += f[x] // every key is one level deeper than the root
	}
	best := -1
	for r := i; r <= k; r++ {
		c := optCost(f, i, r-1) + optCost(f, r+1, k)
		if best == -1 || c < best {
			best = c
		}
	}
	return total + best
}

func format(a []int) string {
	s := make([]string, len(a))
	for i, v := range a {
		s[i] = strconv.Itoa(v)
	}
	return "[" + strings.Join(s, ", ") + "]"
}

func main() {
	fmt.Println("Optimal binary search tree (backtracking)")
	samples := [][]int{{5, 2, 8, 1, 4, 9, 3}, {1, 1, 1, 1, 1, 1, 1}, {3, 1, 4, 1, 5, 9, 2, 6, 5, 3}, {10}}
	if len(os.Args) > 1 {
		var a []int
		for _, s := range os.Args[1:] {
			v, _ := strconv.Atoi(s)
			a = append(a, v)
		}
		samples = [][]int{a}
	}
	for _, f := range samples {
		calls = 0
		c := optCost(f, 0, len(f)-1)
		fmt.Printf("frequencies %s: optimal cost %d (%d calls)\n", format(f), c, calls)
	}
}

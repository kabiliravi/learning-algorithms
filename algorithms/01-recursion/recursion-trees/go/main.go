// Recursion trees: evaluate T(n) = a T(n/2) + n^c exactly and compare level sums
// with the closed form (Erickson, Algorithms, Section 1.7).
// Usage: go run main.go [K]   -- also checks n = 2^0 .. 2^K (default 20).
package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

type recurrence struct {
	a, c   int64
	desc   string
	closed func(n, k int64) int64
}

func pow(x, e int64) int64 {
	r := int64(1)
	for ; e > 0; e-- {
		r *= x
	}
	return r
}

// T evaluates the recurrence directly with T(1) = 1.
func T(a, c, n int64) int64 {
	if n == 1 {
		return 1
	}
	return a*T(a, c, n/2) + pow(n, c)
}

// levelSums returns the work at each depth of the recursion tree.
func levelSums(a, c, n int64) []int64 {
	var sums []int64
	nodes, size := int64(1), n
	for size > 1 {
		sums = append(sums, nodes*pow(size, c)) // a^d nodes, each doing (n/2^d)^c work
		nodes, size = nodes*a, size/2
	}
	return append(sums, nodes) // a^L leaves, each T(1) = 1
}

func main() {
	kmax := int64(20)
	if len(os.Args) > 1 {
		v, _ := strconv.Atoi(os.Args[1])
		kmax = int64(v)
	}
	recs := []recurrence{
		{2, 1, "T(n) = 2 T(n/2) + n    equal levels      -> Theta(n log n)", func(n, k int64) int64 { return n*k + n }},
		{1, 1, "T(n) = 1 T(n/2) + n    decreasing levels -> Theta(n)", func(n, k int64) int64 { return 2*n - 1 }},
		{2, 2, "T(n) = 2 T(n/2) + n^2  decreasing levels -> Theta(n^2)", func(n, k int64) int64 { return 2*n*n - n }},
		{4, 1, "T(n) = 4 T(n/2) + n    increasing levels -> Theta(n^2)", func(n, k int64) int64 { return 2*n*n - n }},
		{3, 1, "T(n) = 3 T(n/2) + n    increasing levels -> Theta(n^lg 3)", func(n, k int64) int64 { return 3*pow(3, k) - 2*n }},
	}
	fmt.Println("Recursion trees, T(1) = 1, n a power of 2")
	for _, r := range recs {
		fmt.Println(r.desc)
		sums := levelSums(r.a, r.c, 16)
		parts := make([]string, len(sums))
		var total int64
		for i, s := range sums {
			parts[i] = strconv.FormatInt(s, 10)
			total += s
		}
		fmt.Printf("  level sums for n = 16: %s (total %d)\n", strings.Join(parts, " "), total)
		ok := "yes"
		for k := int64(0); k <= kmax; k++ {
			if T(r.a, r.c, int64(1)<<k) != r.closed(int64(1)<<k, k) {
				ok = "no"
			}
		}
		fmt.Printf("  T(16) = %d; closed form matches for n = 2^0..2^%d: %s\n", T(r.a, r.c, 16), kmax, ok)
	}
}

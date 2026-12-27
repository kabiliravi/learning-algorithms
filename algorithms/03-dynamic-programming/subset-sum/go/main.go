// Subset Sum by dynamic programming, O(nT) time (Erickson, Algorithms, Section 3.8).
// Usage: go run main.go T X1 X2 ...
package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

// subsetSum fills ss[i][s] (some subset of x[i:] sums to s) and returns one subset.
func subsetSum(x []int, t int) ([]int, bool) {
	n := len(x)
	ss := make([][]bool, n+1)
	for i := range ss {
		ss[i] = make([]bool, t+1)
	}
	ss[n][0] = true
	for i := n - 1; i >= 0; i-- { // row i depends only on row i+1
		for s := 0; s <= t; s++ {
			ss[i][s] = ss[i+1][s] || (s >= x[i] && ss[i+1][s-x[i]])
		}
	}
	if !ss[0][t] {
		return nil, false
	}
	subset := []int{}
	s := t
	for i := 0; i < n; i++ { // reconstruct, preferring to include x[i]
		if s >= x[i] && ss[i+1][s-x[i]] {
			subset = append(subset, x[i])
			s -= x[i]
		}
	}
	return subset, true
}

func format(a []int) string {
	s := make([]string, len(a))
	for i, v := range a {
		s[i] = strconv.Itoa(v)
	}
	return "[" + strings.Join(s, ", ") + "]"
}

func main() {
	fmt.Println("Subset sum (dynamic programming)")
	x := []int{8, 6, 7, 5, 3, 10, 9}
	type tc struct {
		x []int
		t int
	}
	cases := []tc{{x, 15}, {x, 5}, {x, 4}, {x, 48}, {x, 49}, {[]int{}, 0}}
	custom := len(os.Args) > 2
	if custom {
		t, _ := strconv.Atoi(os.Args[1])
		var xs []int
		for _, s := range os.Args[2:] {
			v, _ := strconv.Atoi(s)
			xs = append(xs, v)
		}
		cases = []tc{{xs, t}}
	}
	for _, c := range cases {
		shown := "no subset"
		if s, ok := subsetSum(c.x, c.t); ok {
			shown = format(s)
		}
		fmt.Printf("X=%s T=%d: %s\n", format(c.x), c.t, shown)
	}
	if !custom {
		big := make([]int, 40)
		for i := range big {
			big[i] = (i*37)%101 + 1
		}
		for _, t := range []int{1000, 2023} {
			shown := "no subset"
			if s, ok := subsetSum(big, t); ok {
				sum := 0
				for _, v := range s {
					sum += v
				}
				shown = fmt.Sprintf("%d elements, sum %d", len(s), sum)
			}
			fmt.Printf("n=40 T=%d: %s (%d table cells)\n", t, shown, 41*(t+1))
		}
	}
}

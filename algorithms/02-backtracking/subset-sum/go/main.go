// Subset Sum by backtracking (Erickson, Algorithms, Section 2.3).
// Usage: go run main.go T X1 X2 ...   -- is there a subset of the X's that sums to T?
package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

var calls int

// subsetSum returns a subset of x[i:] summing to t and true, or nil and false.
func subsetSum(x []int, i, t int) ([]int, bool) {
	calls++
	if t == 0 {
		return []int{}, true
	}
	if t < 0 || i == len(x) {
		return nil, false
	}
	if s, ok := subsetSum(x, i+1, t-x[i]); ok { // include x[i] ...
		return append([]int{x[i]}, s...), true
	}
	return subsetSum(x, i+1, t) // ... or exclude it
}

func format(a []int) string {
	s := make([]string, len(a))
	for i, v := range a {
		s[i] = strconv.Itoa(v)
	}
	return "[" + strings.Join(s, ", ") + "]"
}

func main() {
	fmt.Println("Subset sum (backtracking)")
	x := []int{8, 6, 7, 5, 3, 10, 9}
	type tc struct {
		x []int
		t int
	}
	cases := []tc{{x, 15}, {x, 5}, {x, 4}, {x, 48}, {x, 49}, {[]int{}, 0}}
	if len(os.Args) > 2 {
		t, _ := strconv.Atoi(os.Args[1])
		var xs []int
		for _, s := range os.Args[2:] {
			v, _ := strconv.Atoi(s)
			xs = append(xs, v)
		}
		cases = []tc{{xs, t}}
	}
	for _, c := range cases {
		calls = 0
		s, ok := subsetSum(c.x, 0, c.t)
		result := "no subset"
		if ok {
			result = format(s)
		}
		fmt.Printf("X=%s T=%d: %s (%d calls)\n", format(c.x), c.t, result, calls)
	}
}

// Longest increasing subsequence by backtracking, two formulations
// (Erickson, Algorithms, Sections 2.6 and 2.7).
// Usage: go run main.go [N1 N2 ...]   -- length of the LIS of the given integers.
package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

var calls int

func max(a, b int) int {
	if a > b {
		return a
	}
	return b
}

// lisBigger ("is this next?"): LIS of a[j:] whose elements all exceed a[i] (i = -1 means -infinity).
func lisBigger(a []int, i, j int) int {
	calls++
	if j == len(a) {
		return 0
	}
	skip := lisBigger(a, i, j+1)
	if i == -1 || a[j] > a[i] {
		return max(skip, 1+lisBigger(a, j, j+1))
	}
	return skip
}

// lisFirst ("what's next?"): length of the longest increasing subsequence starting with a[i].
func lisFirst(a []int, i int) int {
	calls++
	best := 0
	for j := i + 1; j < len(a); j++ {
		if i == -1 || a[j] > a[i] {
			best = max(best, lisFirst(a, j))
		}
	}
	return 1 + best
}

func format(a []int) string {
	s := make([]string, len(a))
	for i, v := range a {
		s[i] = strconv.Itoa(v)
	}
	return "[" + strings.Join(s, ", ") + "]"
}

func main() {
	fmt.Println("Longest increasing subsequence (backtracking)")
	samples := [][]int{{3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5, 8, 9, 7}, {5, 4, 3, 2, 1}, {1, 2, 3, 4, 5, 6, 7, 8}, {7}, {}}
	if len(os.Args) > 1 {
		var a []int
		for _, s := range os.Args[1:] {
			v, _ := strconv.Atoi(s)
			a = append(a, v)
		}
		samples = [][]int{a}
	}
	for _, a := range samples {
		calls = 0
		x := lisBigger(a, -1, 0)
		c1 := calls
		calls = 0
		y := lisFirst(a, -1) - 1 // the -infinity sentinel is not part of the answer
		c2 := calls
		fmt.Printf("%s: LIS length %d (is-this-next %d calls) = %d (what's-next %d calls)\n", format(a), x, c1, y, c2)
	}
}

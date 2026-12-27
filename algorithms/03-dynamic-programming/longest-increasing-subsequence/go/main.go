// Longest increasing subsequence by dynamic programming, both recurrences
// (Erickson, Algorithms, Section 3.6).
// Usage: go run main.go [N1 N2 ...]
package main

import (
	"fmt"
	"math"
	"os"
	"strconv"
	"strings"
)

func max(a, b int) int {
	if a > b {
		return a
	}
	return b
}

// withSentinel returns b with b[0] = -infinity and b[1..n] = a.
func withSentinel(a []int) []int { return append([]int{math.MinInt64}, a...) }

// lisBiggerTable: first recurrence ('is this next?') over all O(n^2) pairs i < j.
func lisBiggerTable(a []int) int {
	b, n := withSentinel(a), len(a)
	t := make([][]int, n+1)
	for i := range t {
		t[i] = make([]int, n+2)
	}
	for j := n; j >= 1; j-- { // fill columns right to left
		for i := 0; i < j; i++ {
			skip := t[i][j+1]
			if b[i] < b[j] {
				t[i][j] = max(skip, 1+t[j][j+1])
			} else {
				t[i][j] = skip
			}
		}
	}
	return t[0][1]
}

// lisFirstTable: second recurrence ('what's next?'); also reconstructs one LIS.
func lisFirstTable(a []int) (int, []int) {
	b, n := withSentinel(a), len(a)
	first := make([]int, n+1)
	for i := n; i >= 0; i-- {
		best := 0
		for j := i + 1; j <= n; j++ {
			if b[j] > b[i] {
				best = max(best, first[j])
			}
		}
		first[i] = 1 + best
	}
	seq := []int{}
	for i := 0; first[i] > 1; {
		j := i + 1
		for !(b[j] > b[i] && first[j] == first[i]-1) {
			j++
		}
		seq = append(seq, b[j])
		i = j
	}
	return first[0] - 1, seq
}

func format(a []int) string {
	s := make([]string, len(a))
	for i, v := range a {
		s[i] = strconv.Itoa(v)
	}
	return "[" + strings.Join(s, ", ") + "]"
}

func main() {
	fmt.Println("Longest increasing subsequence (dynamic programming)")
	samples := [][]int{{3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5, 8, 9, 7}, {5, 4, 3, 2, 1}, {1, 2, 3, 4, 5, 6, 7, 8}, {7}, {}}
	custom := len(os.Args) > 1
	if custom {
		var a []int
		for _, s := range os.Args[1:] {
			v, _ := strconv.Atoi(s)
			a = append(a, v)
		}
		samples = [][]int{a}
	}
	for _, a := range samples {
		y, seq := lisFirstTable(a)
		fmt.Printf("%s: LIS length %d = %d, one LIS: %s\n", format(a), lisBiggerTable(a), y, format(seq))
	}
	if !custom {
		a := make([]int, 1000)
		for i := range a {
			a[i] = (i*7919 + 13) % 10007
		}
		y, seq := lisFirstTable(a)
		fmt.Printf("n=1000 pseudo-random: LIS length %d = %d, starts %s\n", lisBiggerTable(a), y, format(seq[:5]))
	}
}

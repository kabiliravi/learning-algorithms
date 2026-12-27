// Linear-time selection: Quickselect with median-of-medians pivots
// (Blum, Floyd, Pratt, Rivest, Tarjan; Erickson, Algorithms, Section 1.8).
// Usage: go run main.go K N1 N2 ...   -- prints the K-th smallest (1-based) of the numbers.
package main

import (
	"fmt"
	"os"
	"sort"
	"strconv"
	"strings"
)

var calls int // number of MOMSELECT calls

func sortedCopy(a []int) []int {
	b := append([]int(nil), a...)
	sort.Ints(b)
	return b
}

// momSelect returns the k-th smallest element of a (1 <= k <= len(a)).
func momSelect(a []int, k int) int {
	calls++
	n := len(a)
	if n <= 25 { // brute force small inputs
		return sortedCopy(a)[k-1]
	}
	var medians []int
	for i := 0; i < n; i += 5 {
		end := i + 5
		if end > n {
			end = n
		}
		g := sortedCopy(a[i:end])
		medians = append(medians, g[len(g)/2]) // median of each block of five
	}
	mom := momSelect(medians, len(medians)/2) // pivot
	var less, greater []int
	equal := 0
	for _, x := range a {
		switch {
		case x < mom:
			less = append(less, x)
		case x > mom:
			greater = append(greater, x)
		default:
			equal++
		}
	}
	if k <= len(less) {
		return momSelect(less, k)
	}
	if k <= len(less)+equal {
		return mom
	}
	return momSelect(greater, k-len(less)-equal)
}

func format(a []int) string {
	s := make([]string, len(a))
	for i, v := range a {
		s[i] = strconv.Itoa(v)
	}
	return "[" + strings.Join(s, ", ") + "]"
}

func main() {
	fmt.Println("Median-of-medians selection")
	if len(os.Args) > 2 {
		k, _ := strconv.Atoi(os.Args[1])
		var a []int
		for _, s := range os.Args[2:] {
			v, _ := strconv.Atoi(s)
			a = append(a, v)
		}
		fmt.Printf("%d-th smallest = %d\n", k, momSelect(a, k))
		return
	}
	small := []int{3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5}
	ranks := make([]int, len(small))
	for k := range small {
		ranks[k] = momSelect(small, k+1)
	}
	fmt.Printf("%s by rank: %s\n", format(small), format(ranks))
	a := make([]int, 1000)
	for i := range a {
		a[i] = (i*7919 + 13) % 10007
	}
	s := sortedCopy(a)
	for _, k := range []int{1, 250, 500, 501, 1000} {
		calls = 0
		v := momSelect(a, k)
		fmt.Printf("n=1000 k=%d: %d (sorted check %d, %d calls)\n", k, v, s[k-1], calls)
	}
}

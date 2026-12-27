// Quicksort with Lomuto-style partition (Erickson, Algorithms, Section 1.5).
// Usage: go run main.go [N1 N2 ...]   -- sorts the given integers (default: built-in samples).
package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

// partition rearranges a[lo..hi] around pivot a[p] and returns the pivot's final index.
func partition(a []int, lo, hi, p int) int {
	a[p], a[hi] = a[hi], a[p] // move the pivot to the end
	pivot := a[hi]
	small := lo - 1 // a[lo..small] < pivot
	for i := lo; i < hi; i++ {
		if a[i] < pivot {
			small++
			a[small], a[i] = a[i], a[small]
		}
	}
	a[small+1], a[hi] = a[hi], a[small+1]
	return small + 1
}

func quickSort(a []int, lo, hi int) {
	if lo < hi {
		p := lo + (hi-lo)/2 // middle element as pivot
		r := partition(a, lo, hi, p)
		quickSort(a, lo, r-1)
		quickSort(a, r+1, hi)
	}
}

func format(a []int) string {
	s := make([]string, len(a))
	for i, v := range a {
		s[i] = strconv.Itoa(v)
	}
	return "[" + strings.Join(s, ", ") + "]"
}

func main() {
	samples := [][]int{{38, 27, 43, 3, 9, 82, 10}, {5, 4, 3, 2, 1}, {}, {42}, {3, -1, 3, 0, -1, 2}}
	if len(os.Args) > 1 {
		var a []int
		for _, s := range os.Args[1:] {
			v, _ := strconv.Atoi(s)
			a = append(a, v)
		}
		samples = [][]int{a}
	}
	fmt.Println("Quicksort")
	for _, s := range samples {
		a := append([]int(nil), s...)
		quickSort(a, 0, len(a)-1)
		fmt.Printf("%s -> %s\n", format(s), format(a))
	}
	a := []int{38, 27, 43, 3, 9, 82, 10}
	r := partition(a, 0, len(a)-1, 0)
	fmt.Printf("partition around 38 -> %s, pivot at index %d\n", format(a), r)
}

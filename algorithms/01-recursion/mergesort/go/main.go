// Mergesort (Erickson, Algorithms, Section 1.4).
// Usage: go run main.go [N1 N2 ...]   -- sorts the given integers (default: built-in samples).
package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

// merge merges the sorted runs a[lo:mid] and a[mid:hi].
func merge(a []int, lo, mid, hi int) {
	b := make([]int, 0, hi-lo)
	i, j := lo, mid
	for k := lo; k < hi; k++ {
		switch {
		case j >= hi:
			b = append(b, a[i]); i++
		case i >= mid:
			b = append(b, a[j]); j++
		case a[i] <= a[j]: // <= keeps the sort stable
			b = append(b, a[i]); i++
		default:
			b = append(b, a[j]); j++
		}
	}
	copy(a[lo:hi], b)
}

func mergeSort(a []int, lo, hi int) {
	if hi-lo > 1 {
		mid := (lo + hi) / 2
		mergeSort(a, lo, mid) // recursion fairy sorts each half
		mergeSort(a, mid, hi)
		merge(a, lo, mid, hi)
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
	fmt.Println("Mergesort")
	for _, s := range samples {
		a := append([]int(nil), s...)
		mergeSort(a, 0, len(a))
		fmt.Printf("%s -> %s\n", format(s), format(a))
	}
}

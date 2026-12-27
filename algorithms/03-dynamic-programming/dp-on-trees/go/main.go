// Dynamic programming on trees: maximum independent set in a rooted tree
// (Erickson, Algorithms, Section 3.10).
// Usage: go run main.go P0 P1 ... -- parent of each vertex (-1 for the root; parent[v] < v).
package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

func treeMIS(parent []int) (int, []int) {
	n := len(parent)
	children := make([][]int, n)
	for v := 1; v < n; v++ {
		children[parent[v]] = append(children[parent[v]], v)
	}
	yes := make([]int, n) // MISyes(v): best set in subtree(v) containing v
	no := make([]int, n)  // MISno(v):  best set in subtree(v) excluding v
	for v := n - 1; v >= 0; v-- { // children before parents
		yes[v] = 1
		for _, w := range children[v] {
			yes[v] += no[w]
			if yes[w] > no[w] {
				no[v] += yes[w]
			} else {
				no[v] += no[w]
			}
		}
	}
	taken := make([]bool, n)
	chosen := []int{}
	for v := 0; v < n; v++ { // reconstruct top-down
		parentTaken := v > 0 && taken[parent[v]]
		taken[v] = !parentTaken && yes[v] >= no[v]
		if taken[v] {
			chosen = append(chosen, v)
		}
	}
	best := no[0]
	if yes[0] > best {
		best = yes[0]
	}
	return best, chosen
}

func format(a []int) string {
	s := make([]string, len(a))
	for i, v := range a {
		s[i] = strconv.Itoa(v)
	}
	return "[" + strings.Join(s, ", ") + "]"
}

func main() {
	fmt.Println("Maximum independent set in a tree")
	trees := [][]int{
		{-1, 0, 0, 1, 1, 2, 2, 3, 3, 6},
		{-1, 0, 1, 2, 3, 4, 5},
		{-1, 0, 0, 0, 0, 0},
		{-1},
		{-1, 0, 0, 0, 1, 1, 2, 3, 3, 3, 4, 7, 7, 9}}
	if len(os.Args) > 1 {
		var p []int
		for _, s := range os.Args[1:] {
			v, _ := strconv.Atoi(s)
			p = append(p, v)
		}
		trees = [][]int{p}
	}
	for _, parent := range trees {
		size, chosen := treeMIS(parent)
		fmt.Printf("parents %s: MIS size %d, vertices %s\n", format(parent), size, format(chosen))
	}
}

// Optimal binary search trees by dynamic programming, O(n^3) (Erickson, Algorithms, Section 3.9).
// Usage: go run main.go [F1 F2 ...]   -- access frequencies of keys 1..n in sorted order.
package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

// optimalBST returns cost[i][k] for keys i..k (1-based) and root[i][k], the smallest optimal root.
func optimalBST(f []int) ([][]int, [][]int) {
	n := len(f)
	pre := make([]int, n+1)
	for i := 0; i < n; i++ {
		pre[i+1] = pre[i] + f[i] // F(i, k) = pre[k] - pre[i-1]
	}
	cost := make([][]int, n+2)
	root := make([][]int, n+2)
	for i := range cost {
		cost[i] = make([]int, n+2)
		root[i] = make([]int, n+2)
	}
	for d := 0; d < n; d++ { // by increasing interval length k - i = d
		for i := 1; i+d <= n; i++ {
			k := i + d
			best, bestR := -1, 0
			for r := i; r <= k; r++ {
				c := cost[i][r-1] + cost[r+1][k]
				if best == -1 || c < best {
					best, bestR = c, r
				}
			}
			cost[i][k] = pre[k] - pre[i-1] + best
			root[i][k] = bestR
		}
	}
	return cost, root
}

func render(root [][]int, i, k int) string {
	if i > k {
		return "-"
	}
	r := root[i][k]
	if i == k {
		return strconv.Itoa(r)
	}
	return fmt.Sprintf("%d(%s, %s)", r, render(root, i, r-1), render(root, r+1, k))
}

func format(a []int) string {
	s := make([]string, len(a))
	for i, v := range a {
		s[i] = strconv.Itoa(v)
	}
	return "[" + strings.Join(s, ", ") + "]"
}

func main() {
	fmt.Println("Optimal binary search tree (dynamic programming); keys are 1..n")
	samples := [][]int{{5, 2, 8, 1, 4, 9, 3}, {1, 1, 1, 1, 1, 1, 1}, {3, 1, 4, 1, 5, 9, 2, 6, 5, 3}, {10}}
	custom := len(os.Args) > 1
	if custom {
		var a []int
		for _, s := range os.Args[1:] {
			v, _ := strconv.Atoi(s)
			a = append(a, v)
		}
		samples = [][]int{a}
	}
	for _, f := range samples {
		cost, root := optimalBST(f)
		n := len(f)
		fmt.Printf("frequencies %s: optimal cost %d, tree %s\n", format(f), cost[1][n], render(root, 1, n))
	}
	if !custom {
		f := make([]int, 60)
		for i := range f {
			f[i] = (i*13)%17 + 1
		}
		cost, root := optimalBST(f)
		fmt.Printf("n=60: optimal cost %d, root %d\n", cost[1][60], root[1][60])
	}
}

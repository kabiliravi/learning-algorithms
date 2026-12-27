// Storing files on tape: greedy order by length / frequency ratio (Erickson, Algorithms, Section 4.1).
// Usage: go run main.go L1 F1 L2 F2 ...   -- length and access frequency of each file.
package main

import (
	"fmt"
	"os"
	"sort"
	"strconv"
	"strings"
)

// cost: sum over files k of F[k] * (length of everything up to and including k).
func cost(order, length, freq []int) int {
	total, pos := 0, 0
	for _, k := range order {
		pos += length[k]
		total += freq[k] * pos
	}
	return total
}

// greedyOrder sorts by increasing L/F, comparing L[i]*F[j] with L[j]*F[i].
func greedyOrder(length, freq []int) []int {
	order := make([]int, len(length))
	for i := range order {
		order[i] = i
	}
	sort.SliceStable(order, func(x, y int) bool {
		i, j := order[x], order[y]
		return length[i]*freq[j] < length[j]*freq[i]
	})
	return order
}

// bruteForce tries every permutation to confirm the greedy order is optimal.
func bruteForce(length, freq, prefix []int, used []bool) int {
	n := len(length)
	if len(prefix) == n {
		return cost(prefix, length, freq)
	}
	best := -1
	for k := 0; k < n; k++ {
		if !used[k] {
			used[k] = true
			c := bruteForce(length, freq, append(prefix, k), used)
			used[k] = false
			if best == -1 || c < best {
				best = c
			}
		}
	}
	return best
}

func format(a []int) string {
	s := make([]string, len(a))
	for i, v := range a {
		s[i] = strconv.Itoa(v)
	}
	return "[" + strings.Join(s, ", ") + "]"
}

func main() {
	fmt.Println("Storing files on tape")
	cases := [][2][]int{{{8, 3, 5, 2, 7, 4}, {1, 1, 1, 1, 1, 1}}, {{8, 3, 5, 2, 7, 4}, {9, 1, 4, 1, 6, 2}}}
	if len(os.Args) > 2 {
		var l, f []int
		for i, s := range os.Args[1:] {
			v, _ := strconv.Atoi(s)
			if i%2 == 0 {
				l = append(l, v)
			} else {
				f = append(f, v)
			}
		}
		cases = [][2][]int{{l, f}}
	}
	for _, c := range cases {
		length, freq := c[0], c[1]
		n := len(length)
		identity := make([]int, n)
		for i := range identity {
			identity[i] = i
		}
		order := greedyOrder(length, freq)
		best := bruteForce(length, freq, nil, make([]bool, n))
		fmt.Printf("lengths %s frequencies %s\n", format(length), format(freq))
		fmt.Printf("  given order cost %d\n", cost(identity, length, freq))
		fmt.Printf("  greedy order %s cost %d; brute-force optimum %d\n", format(order), cost(order, length, freq), best)
	}
}

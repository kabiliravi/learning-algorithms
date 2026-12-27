// Scheduling classes (interval scheduling): greedy by earliest finish time
// (Erickson, Algorithms, Section 4.2).
// Usage: go run main.go S1 F1 S2 F2 ...   -- start and finish times of each class (closed intervals).
package main

import (
	"fmt"
	"os"
	"sort"
	"strconv"
	"strings"
)

type class struct{ s, f int }

// greedySchedule repeatedly takes the compatible class that finishes first.
func greedySchedule(classes []class) []int {
	order := make([]int, len(classes))
	for i := range order {
		order[i] = i
	}
	sort.SliceStable(order, func(x, y int) bool { return classes[order[x]].f < classes[order[y]].f })
	var chosen []int
	for _, i := range order {
		if len(chosen) == 0 || classes[i].s > classes[chosen[len(chosen)-1]].f {
			chosen = append(chosen, i)
		}
	}
	return chosen
}

// bruteForce returns the size of the largest set of disjoint classes over all 2^n subsets.
func bruteForce(classes []class) int {
	n, best := len(classes), 0
	for mask := 0; mask < 1<<n; mask++ {
		var chosen []class
		for i := 0; i < n; i++ {
			if mask>>i&1 == 1 {
				chosen = append(chosen, classes[i])
			}
		}
		sort.Slice(chosen, func(a, b int) bool { return chosen[a].s < chosen[b].s })
		ok := true
		for k := 1; k < len(chosen); k++ {
			if chosen[k].s <= chosen[k-1].f {
				ok = false
			}
		}
		if ok && len(chosen) > best {
			best = len(chosen)
		}
	}
	return best
}

func main() {
	classes := []class{{1, 4}, {3, 5}, {0, 6}, {5, 7}, {3, 9}, {5, 9}, {6, 10}, {8, 11}, {8, 12}, {2, 14}, {12, 16}}
	if len(os.Args) > 2 {
		classes = nil
		for i := 1; i+1 < len(os.Args); i += 2 {
			s, _ := strconv.Atoi(os.Args[i])
			f, _ := strconv.Atoi(os.Args[i+1])
			classes = append(classes, class{s, f})
		}
	}
	fmt.Println("Class scheduling (earliest finish time first)")
	var parts []string
	for i, c := range classes {
		parts = append(parts, fmt.Sprintf("%d:[%d,%d]", i, c.s, c.f))
	}
	fmt.Println("classes: " + strings.Join(parts, " "))
	chosen := greedySchedule(classes)
	parts = nil
	for _, i := range chosen {
		parts = append(parts, fmt.Sprintf("%d:[%d,%d]", i, classes[i].s, classes[i].f))
	}
	fmt.Println("greedy picks: " + strings.Join(parts, " "))
	fmt.Printf("greedy count %d, brute-force maximum %d\n", len(chosen), bruteForce(classes))
}

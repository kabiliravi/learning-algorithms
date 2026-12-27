// Huntington-Hill congressional apportionment (Erickson, Algorithms, Section 0.3).
// Usage: go run main.go [R]   -- R = total number of seats (default 30).
package main

import (
	"fmt"
	"math"
	"os"
	"strconv"
)

var states = []string{"Alpha", "Bravo", "Charlie", "Delta", "Echo", "Foxtrot"}
var pop = []int64{4802982, 721523, 6392017, 2915918, 37253956, 1052567}

// priority returns P / sqrt(r(r+1)).
func priority(p int64, reps int) float64 {
	return float64(p) / math.Sqrt(float64(reps*(reps+1)))
}

func apportion(pop []int64, seats int, log bool) []int {
	n := len(pop)
	rep := make([]int, n)
	for i := range rep {
		rep[i] = 1 // every state gets its first representative
	}
	for seat := n + 1; seat <= seats; seat++ {
		best := 0 // EXTRACTMAX by linear scan (ties -> lowest index)
		for s := 1; s < n; s++ {
			if priority(pop[s], rep[s]) > priority(pop[best], rep[best]) {
				best = s
			}
		}
		if log {
			fmt.Printf("  seat %2d -> %-8s priority %d\n", seat, states[best], int64(math.Floor(priority(pop[best], rep[best]))))
		}
		rep[best]++
	}
	return rep
}

func main() {
	seats := 30
	if len(os.Args) > 1 {
		seats, _ = strconv.Atoi(os.Args[1])
	}
	fmt.Printf("Huntington-Hill apportionment of %d seats\n", seats)
	rep := apportion(pop, seats, true)
	var total int64
	for _, p := range pop {
		total += p
	}
	for i, name := range states {
		quota := pop[i] * int64(seats) * 1000 / total // exact quota x 1000
		fmt.Printf("%-8s pop %9d quota %d.%03d seats %d\n", name, pop[i], quota/1000, quota%1000, rep[i])
	}
}

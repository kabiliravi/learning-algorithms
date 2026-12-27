// Peasant multiplication / duplation and mediation (Erickson, Algorithms, Section 0.2).
// Usage: go run main.go [X Y]   -- X and Y are non-negative integers.
package main

import (
	"fmt"
	"os"
	"strconv"
)

func peasantMultiply(x, y uint64, trace bool) uint64 {
	var prod uint64
	for x > 0 {
		odd := x%2 == 1
		if odd {
			prod += y
		}
		if trace {
			note := "even"
			if odd {
				note = "odd -> add"
			}
			fmt.Printf("  x=%-6d y=%-8d %s  prod=%d\n", x, y, note, prod)
		}
		x /= 2 // mediation: halve
		y += y // duplation: double
	}
	return prod
}

func main() {
	fmt.Println("Peasant multiplication (duplation and mediation)")
	pairs := [][2]uint64{{123, 456}, {0, 7}, {1, 99}, {65535, 65537}}
	if len(os.Args) == 3 {
		x, _ := strconv.ParseUint(os.Args[1], 10, 64)
		y, _ := strconv.ParseUint(os.Args[2], 10, 64)
		pairs = [][2]uint64{{x, y}}
	}
	for t, p := range pairs {
		fmt.Printf("%d x %d = %d\n", p[0], p[1], peasantMultiply(p[0], p[1], t == 0))
	}
}

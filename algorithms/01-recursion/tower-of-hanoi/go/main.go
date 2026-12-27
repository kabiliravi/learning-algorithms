// Tower of Hanoi (Erickson, Algorithms, Section 1.3).
// Usage: go run main.go [N]   -- prints the moves for N disks (default 3).
package main

import (
	"fmt"
	"os"
	"strconv"
)

type move struct {
	disk     int
	src, dst string
}

func hanoi(n int, src, dst, tmp string, moves *[]move) {
	if n > 0 {
		hanoi(n-1, src, tmp, dst, moves)        // move the n-1 smaller disks out of the way
		*moves = append(*moves, move{n, src, dst}) // move the largest disk
		hanoi(n-1, tmp, dst, src, moves)        // move the smaller disks back on top
	}
}

func main() {
	n := 3
	if len(os.Args) > 1 {
		n, _ = strconv.Atoi(os.Args[1])
	}
	var moves []move
	hanoi(n, "A", "C", "B", &moves)
	fmt.Printf("Tower of Hanoi with %d disks: %d moves\n", n, len(moves))
	for i, m := range moves {
		if i == 32 {
			fmt.Println("  ...")
			break
		}
		fmt.Printf("  move disk %d from %s to %s\n", m.disk, m.src, m.dst)
	}
	for k := 1; k <= 10; k++ {
		var m []move
		hanoi(k, "A", "C", "B", &m)
		fmt.Printf("T(%d) = %d = 2^%d - 1\n", k, len(m), k)
	}
}

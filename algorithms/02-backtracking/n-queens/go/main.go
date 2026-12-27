// N Queens by backtracking (Erickson, Algorithms, Section 2.1).
// Usage: go run main.go [N]   -- counts solutions for N (default 8) and prints the first one.
package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

// placeQueens: q[0..r-1] holds legal queens in rows 0..r-1; try every column for row r.
func placeQueens(q []int, r, n int, solutions *[][]int) {
	if r == n {
		*solutions = append(*solutions, append([]int(nil), q...))
		return
	}
	for j := 0; j < n; j++ {
		legal := true
		for i := 0; i < r; i++ {
			if q[i] == j || q[i] == j+r-i || q[i] == j-r+i {
				legal = false
				break
			}
		}
		if legal {
			q[r] = j
			placeQueens(q, r+1, n, solutions)
		}
	}
}

func main() {
	n := 8
	if len(os.Args) > 1 {
		n, _ = strconv.Atoi(os.Args[1])
	}
	fmt.Println("N Queens")
	for k := 1; k <= 10; k++ {
		var sols [][]int
		placeQueens(make([]int, k), 0, k, &sols)
		fmt.Printf("n=%d: %d solutions\n", k, len(sols))
	}
	var sols [][]int
	placeQueens(make([]int, n), 0, n, &sols)
	if len(sols) > 0 {
		first := sols[0]
		cols := make([]string, n)
		for i, c := range first {
			cols[i] = strconv.Itoa(c + 1)
		}
		fmt.Printf("first solution for n=%d (column of the queen in each row, 1-based): [%s]\n", n, strings.Join(cols, ", "))
		for _, c := range first {
			row := make([]string, n)
			for j := range row {
				row[j] = "."
				if j == c {
					row[j] = "Q"
				}
			}
			fmt.Println(strings.Join(row, " "))
		}
	}
}

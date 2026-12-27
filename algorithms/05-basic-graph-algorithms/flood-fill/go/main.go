// Flood fill as a graph reduction: pixels are vertices, 4-neighbors of the same color are edges
// (Erickson, Algorithms, Section 5.7).
// Usage: go run main.go [ROW COL]   -- fill the region containing pixel (ROW, COL) with '*'.
package main

import (
	"fmt"
	"os"
	"strconv"
)

var image = []string{"..##......", ".#..#..##.", ".#..#.#..#", "..##..#..#", "......#.#.", ".###...#.."}

// floodFill recolors the 4-connected region of (r, c) and returns the number of pixels changed.
func floodFill(img [][]byte, r, c int, color byte) int {
	old := img[r][c]
	if old == color {
		return 0
	}
	stack := [][2]int{{r, c}}
	changed := 0
	for len(stack) > 0 { // whatever-first search on the implicit grid graph
		p := stack[len(stack)-1]
		stack = stack[:len(stack)-1]
		i, j := p[0], p[1]
		if i >= 0 && i < len(img) && j >= 0 && j < len(img[0]) && img[i][j] == old {
			img[i][j] = color
			changed++
			stack = append(stack, [2]int{i - 1, j}, [2]int{i + 1, j}, [2]int{i, j - 1}, [2]int{i, j + 1})
		}
	}
	return changed
}

type seed struct {
	r, c  int
	color byte
}

func main() {
	seeds := []seed{{1, 2, '*'}, {2, 7, 'o'}, {0, 0, '~'}}
	if len(os.Args) == 3 {
		r, _ := strconv.Atoi(os.Args[1])
		c, _ := strconv.Atoi(os.Args[2])
		seeds = []seed{{r, c, '*'}}
	}
	img := make([][]byte, len(image))
	for i, row := range image {
		img[i] = []byte(row)
	}
	fmt.Println("Flood fill")
	fmt.Println("before:")
	for _, row := range img {
		fmt.Println("  " + string(row))
	}
	for _, s := range seeds {
		fmt.Printf("fill (%d,%d) with '%c': %d pixels\n", s.r, s.c, s.color, floodFill(img, s.r, s.c, s.color))
	}
	fmt.Println("after:")
	for _, row := range img {
		fmt.Println("  " + string(row))
	}
}

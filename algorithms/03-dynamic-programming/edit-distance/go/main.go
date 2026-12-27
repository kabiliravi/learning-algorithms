// Edit distance (Levenshtein) by dynamic programming (Erickson, Algorithms, Section 3.7).
// Usage: go run main.go [A B]   -- prints the distance and an optimal alignment.
package main

import (
	"fmt"
	"os"
)

func min3(a, b, c int) int {
	if b < a {
		a = b
	}
	if c < a {
		a = c
	}
	return a
}

func diff(x, y byte) int {
	if x != y {
		return 1
	}
	return 0
}

// editDistance: e[i][j] = minimum edits turning a[:i] into b[:j].
func editDistance(a, b string) [][]int {
	m, n := len(a), len(b)
	e := make([][]int, m+1)
	for i := range e {
		e[i] = make([]int, n+1)
		e[i][0] = i
	}
	for j := 0; j <= n; j++ {
		e[0][j] = j
	}
	for i := 1; i <= m; i++ { // row-major order: up, left and diagonal are ready
		for j := 1; j <= n; j++ {
			e[i][j] = min3(e[i][j-1]+1, e[i-1][j]+1, e[i-1][j-1]+diff(a[i-1], b[j-1]))
		}
	}
	return e
}

// alignment walks back from (m, n), preferring diagonal, then deletion, then insertion.
func alignment(a, b string, e [][]int) (string, string) {
	var top, bot []byte
	i, j := len(a), len(b)
	for i > 0 || j > 0 {
		switch {
		case i > 0 && j > 0 && e[i][j] == e[i-1][j-1]+diff(a[i-1], b[j-1]):
			i, j = i-1, j-1
			top, bot = append(top, a[i]), append(bot, b[j])
		case i > 0 && e[i][j] == e[i-1][j]+1:
			i--
			top, bot = append(top, a[i]), append(bot, '-')
		default:
			j--
			top, bot = append(top, '-'), append(bot, b[j])
		}
	}
	for l, r := 0, len(top)-1; l < r; l, r = l+1, r-1 {
		top[l], top[r] = top[r], top[l]
		bot[l], bot[r] = bot[r], bot[l]
	}
	return string(top), string(bot)
}

func printTable(a, b string, e [][]int) {
	fmt.Print("      ")
	for i := 0; i < len(b); i++ {
		fmt.Printf("%3c", b[i])
	}
	fmt.Println()
	for i := 0; i <= len(a); i++ {
		label := ""
		if i > 0 {
			label = string(a[i-1])
		}
		fmt.Printf("%3s", label)
		for _, v := range e[i] {
			fmt.Printf("%3d", v)
		}
		fmt.Println()
	}
}

func main() {
	fmt.Println("Edit distance")
	pairs := [][2]string{{"FOOD", "MONEY"}, {"ALGORITHM", "ALTRUISTIC"}, {"KITTEN", "SITTING"}, {"", "ABC"}}
	if len(os.Args) == 3 {
		pairs = [][2]string{{os.Args[1], os.Args[2]}}
	}
	for t, p := range pairs {
		a, b := p[0], p[1]
		e := editDistance(a, b)
		top, bot := alignment(a, b, e)
		fmt.Printf("%s -> %s: distance %d\n", a, b, e[len(a)][len(b)])
		fmt.Printf("  %s\n  %s\n", top, bot)
		if t == 0 {
			printTable(a, b, e)
		}
	}
}

// Lattice multiplication (Erickson, Algorithms, Section 0.2).
// Usage: go run main.go [X Y]   -- X and Y are non-negative decimal integers.
package main

import (
	"fmt"
	"os"
	"strings"
)

func latticeMultiply(a, b string) string {
	m, n := len(a), len(b)
	x := make([]int, m) // x[i] is the digit of 10^i
	y := make([]int, n)
	for i := 0; i < m; i++ {
		x[i] = int(a[m-1-i] - '0')
	}
	for j := 0; j < n; j++ {
		y[j] = int(b[n-1-j] - '0')
	}
	z := make([]int, m+n)
	hold := 0
	for k := 0; k < m+n; k++ { // one diagonal per output digit
		for i := 0; i < m; i++ {
			if j := k - i; j >= 0 && j < n {
				hold += x[i] * y[j]
			}
		}
		z[k] = hold % 10
		hold /= 10 // carry into the next diagonal
	}
	top := m + n - 1
	for top > 0 && z[top] == 0 {
		top--
	}
	var sb strings.Builder
	for k := top; k >= 0; k-- {
		sb.WriteByte(byte('0' + z[k]))
	}
	return sb.String()
}

func main() {
	fmt.Println("Lattice multiplication")
	pairs := [][2]string{{"934", "314"}, {"1234", "5678"}, {"0", "99"}, {"99999999999999999999", "99999999999999999999"}}
	if len(os.Args) == 3 {
		pairs = [][2]string{{os.Args[1], os.Args[2]}}
	}
	for _, p := range pairs {
		fmt.Printf("%s x %s = %s\n", p[0], p[1], latticeMultiply(p[0], p[1]))
	}
}

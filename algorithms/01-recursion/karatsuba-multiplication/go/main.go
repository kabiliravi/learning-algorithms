// Karatsuba fast multiplication on decimal digit arrays (Erickson, Algorithms, Section 1.9).
// Usage: go run main.go [X Y]   -- multiplies two non-negative decimal integers.
// Digits are stored little-endian: d[0] is the ones digit.
package main

import (
	"fmt"
	"os"
	"strings"
)

var count int // single-digit multiplications performed

func trim(a []int) []int {
	for len(a) > 1 && a[len(a)-1] == 0 {
		a = a[:len(a)-1]
	}
	return a
}

func at(a []int, i int) int {
	if i < len(a) {
		return a[i]
	}
	return 0
}

func add(a, b []int) []int {
	n := len(a)
	if len(b) > n {
		n = len(b)
	}
	out := make([]int, n+1)
	carry := 0
	for i := 0; i <= n; i++ {
		s := at(a, i) + at(b, i) + carry
		out[i], carry = s%10, s/10
	}
	return trim(out)
}

// sub returns a - b, assuming a >= b.
func sub(a, b []int) []int {
	out := make([]int, len(a))
	borrow := 0
	for i := range a {
		s := a[i] - at(b, i) - borrow
		borrow = 0
		if s < 0 {
			s, borrow = s+10, 1
		}
		out[i] = s
	}
	return trim(out)
}

func shift(a []int, k int) []int { return append(make([]int, k), a...) } // times 10^k

func pad(a []int, n int) []int { return append(append([]int(nil), a...), make([]int, n-len(a))...) }

func karatsuba(x, y []int) []int {
	n := len(x)
	if len(y) > n {
		n = len(y)
	}
	x, y = pad(x, n), pad(y, n)
	if n == 1 {
		count++
		p := x[0] * y[0]
		return trim([]int{p % 10, p / 10})
	}
	m := n / 2
	x0, x1, y0, y1 := x[:m], x[m:], y[:m], y[m:] // x = x1*10^m + x0
	a := karatsuba(x1, y1)
	b := karatsuba(x0, y0)
	c := karatsuba(add(x0, x1), add(y0, y1))
	e := sub(sub(c, a), b) // e = x1*y0 + x0*y1
	return add(add(shift(a, 2*m), shift(e, m)), b)
}

func toDigits(s string) []int {
	d := make([]int, len(s))
	for i := range s {
		d[i] = int(s[len(s)-1-i] - '0')
	}
	return d
}

func toStr(d []int) string {
	var sb strings.Builder
	for i := len(d) - 1; i >= 0; i-- {
		sb.WriteByte(byte('0' + d[i]))
	}
	return sb.String()
}

func main() {
	fmt.Println("Karatsuba multiplication")
	pairs := [][2]string{{"1234", "5678"}, {"0", "12345"},
		{"3141592653589793238462643383279", "2718281828459045235360287471352"}}
	custom := len(os.Args) == 3
	if custom {
		pairs = [][2]string{{os.Args[1], os.Args[2]}}
	}
	for _, p := range pairs {
		count = 0
		r := toStr(karatsuba(toDigits(p[0]), toDigits(p[1])))
		fmt.Printf("%s x %s = %s (%d digit products)\n", p[0], p[1], r, count)
	}
	if !custom {
		fmt.Println("digits n | Karatsuba digit products | schoolbook n^2")
		for _, n := range []int{1, 2, 4, 8, 16, 32, 64, 128, 256} {
			x, y := make([]int, n), make([]int, n)
			for i := 0; i < n; i++ {
				x[i], y[i] = (i*7+3)%10, (i*3+1)%10
			}
			count = 0
			karatsuba(x, y)
			fmt.Printf("%8d | %24d | %14d\n", n, count, n*n)
		}
	}
}

// Exponentiation: SlowPower vs Pingala's (divide and conquer) vs Peasant (repeated squaring)
// (Erickson, Algorithms, Section 1.10). Computes a^n mod P with P = 1_000_000_007.
// Usage: go run main.go [A N]   -- computes A^N mod P (N >= 1).
package main

import (
	"fmt"
	"os"
	"strconv"
)

const P = 1000000007

var mults int // multiplications performed

func mul(x, y uint64) uint64 { mults++; return x * y % P }

func slowPower(a uint64, n int) uint64 {
	x := a
	for i := 1; i < n; i++ {
		x = mul(x, a)
	}
	return x
}

// pingalaPower: a^n = (a^(n/2))^2, times a if n is odd.
func pingalaPower(a uint64, n int) uint64 {
	if n == 1 {
		return a
	}
	x := pingalaPower(a, n/2)
	if n%2 == 0 {
		return mul(x, x)
	}
	return mul(mul(x, x), a)
}

// peasantPower: a^n = (a^2)^(n/2), times a if n is odd.
func peasantPower(a uint64, n int) uint64 {
	if n == 1 {
		return a
	}
	if n%2 == 0 {
		return peasantPower(mul(a, a), n/2)
	}
	return mul(peasantPower(mul(a, a), n/2), a)
}

func main() {
	fmt.Printf("Exponentiation mod %d\n", P)
	cases := [][2]uint64{{3, 13}, {2, 100}, {5, 1}, {7, 1000000}, {123456789, P - 1}}
	if len(os.Args) == 3 {
		a, _ := strconv.ParseUint(os.Args[1], 10, 64)
		n, _ := strconv.ParseUint(os.Args[2], 10, 64)
		cases = [][2]uint64{{a, n}}
	}
	for _, c := range cases {
		a, n := c[0], int(c[1])
		mults = 0
		r1 := pingalaPower(a%P, n)
		m1 := mults
		mults = 0
		r2 := peasantPower(a%P, n)
		m2 := mults
		slow := "skipped"
		if n <= 1000000 {
			mults = 0
			if slowPower(a%P, n) != r1 {
				panic("mismatch")
			}
			slow = strconv.Itoa(mults)
		}
		if r1 != r2 {
			panic("mismatch")
		}
		fmt.Printf("%d^%d = %d | multiplications: slow %s, pingala %d, peasant %d\n", a, n, r1, slow, m1, m2)
	}
}

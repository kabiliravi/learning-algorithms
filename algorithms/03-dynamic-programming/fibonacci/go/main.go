// Fibonacci numbers: backtracking vs memoization vs dynamic programming vs matrix powers
// (Erickson, Algorithms, Sections 3.1 and 3.2).
// Usage: go run main.go [N]   -- 0 <= N <= 92 so F(N) fits in int64.
package main

import (
	"fmt"
	"os"
	"strconv"
)

var calls, mults int

func recFibo(n int) int64 {
	calls++
	if n < 2 {
		return int64(n)
	}
	return recFibo(n-1) + recFibo(n-2)
}

func memFibo(n int, memo map[int]int64) int64 {
	if n < 2 {
		return int64(n)
	}
	if v, ok := memo[n]; ok {
		return v
	}
	v := memFibo(n-1, memo) + memFibo(n-2, memo)
	memo[n] = v
	return v
}

func iterFibo(n int) int64 {
	f := make([]int64, n+2)
	f[1] = 1
	for i := 2; i <= n; i++ {
		f[i] = f[i-1] + f[i-2]
	}
	return f[n]
}

func iterFibo2(n int) int64 {
	prev, curr := int64(1), int64(0) // remember only the last two values
	for i := 0; i < n; i++ {
		prev, curr = curr, prev+curr
	}
	return curr
}

type mat [2][2]int64

func matMul(a, b mat) mat {
	mults++
	return mat{{a[0][0]*b[0][0] + a[0][1]*b[1][0], a[0][0]*b[0][1] + a[0][1]*b[1][1]},
		{a[1][0]*b[0][0] + a[1][1]*b[1][0], a[1][0]*b[0][1] + a[1][1]*b[1][1]}}
}

// matPow computes m^n for n >= 1 by repeated squaring.
func matPow(m mat, n int) mat {
	if n == 1 {
		return m
	}
	half := matPow(m, n/2)
	sq := matMul(half, half)
	if n%2 == 0 {
		return sq
	}
	return matMul(sq, m)
}

// fastFibo uses [[0,1],[1,1]]^n = [[F(n-1), F(n)], [F(n), F(n+1)]].
func fastFibo(n int) int64 {
	if n == 0 {
		return 0
	}
	return matPow(mat{{0, 1}, {1, 1}}, n)[0][1]
}

func main() {
	n := 90
	if len(os.Args) > 1 {
		n, _ = strconv.Atoi(os.Args[1])
	}
	fmt.Println("Fibonacci numbers")
	fmt.Println("   n | F(n)  | RECFIBO calls")
	for _, k := range []int{0, 1, 2, 5, 10, 15, 20, 25} {
		calls = 0
		f := recFibo(k)
		fmt.Printf("%4d | %-5d | %d\n", k, f, calls)
	}
	memo := map[int]int64{}
	v := memFibo(n, memo)
	fmt.Printf("MEMFIBO(%d)   = %d (%d memo entries)\n", n, v, len(memo))
	fmt.Printf("ITERFIBO(%d)  = %d\n", n, iterFibo(n))
	fmt.Printf("ITERFIBO2(%d) = %d\n", n, iterFibo2(n))
	mults = 0
	f := fastFibo(n)
	fmt.Printf("FASTFIBO(%d)  = %d (%d 2x2 matrix multiplications)\n", n, f, mults)
}

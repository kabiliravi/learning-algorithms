"""Fibonacci numbers: backtracking vs memoization vs dynamic programming vs matrix powers
(Erickson, Algorithms, Sections 3.1 and 3.2).

Usage: python main.py [N]   -- 0 <= N <= 92 so F(N) fits in a signed 64-bit integer.
"""
import sys

calls = 0
mults = 0


def rec_fibo(n: int) -> int:
    global calls
    calls += 1
    return n if n < 2 else rec_fibo(n - 1) + rec_fibo(n - 2)


def mem_fibo(n: int, memo: dict) -> int:
    if n < 2:
        return n
    if n not in memo:
        memo[n] = mem_fibo(n - 1, memo) + mem_fibo(n - 2, memo)
    return memo[n]


def iter_fibo(n: int) -> int:
    f = [0] * (n + 2)
    f[1] = 1
    for i in range(2, n + 1):
        f[i] = f[i - 1] + f[i - 2]
    return f[n]


def iter_fibo2(n: int) -> int:
    prev, curr = 1, 0          # F(-1), F(0): remember only the last two values
    for _ in range(n):
        prev, curr = curr, prev + curr
    return curr


def mat_mul(a, b):
    global mults
    mults += 1
    return [[a[0][0] * b[0][0] + a[0][1] * b[1][0], a[0][0] * b[0][1] + a[0][1] * b[1][1]],
            [a[1][0] * b[0][0] + a[1][1] * b[1][0], a[1][0] * b[0][1] + a[1][1] * b[1][1]]]


def mat_pow(m, n):
    """m^n for n >= 1 by repeated squaring (Pingala)."""
    if n == 1:
        return m
    half = mat_pow(m, n // 2)
    sq = mat_mul(half, half)
    return sq if n % 2 == 0 else mat_mul(sq, m)


def fast_fibo(n: int) -> int:
    """[[0,1],[1,1]]^n = [[F(n-1), F(n)], [F(n), F(n+1)]]."""
    return 0 if n == 0 else mat_pow([[0, 1], [1, 1]], n)[0][1]


def main() -> None:
    global calls, mults
    n = int(sys.argv[1]) if len(sys.argv) > 1 else 90
    print("Fibonacci numbers")
    print("   n | F(n)  | RECFIBO calls")
    for k in [0, 1, 2, 5, 10, 15, 20, 25]:
        calls = 0
        f = rec_fibo(k)
        print(f"{k:>4} | {f:<5} | {calls}")
    memo = {}
    print(f"MEMFIBO({n})   = {mem_fibo(n, memo)} ({len(memo)} memo entries)")
    print(f"ITERFIBO({n})  = {iter_fibo(n)}")
    print(f"ITERFIBO2({n}) = {iter_fibo2(n)}")
    mults = 0
    print(f"FASTFIBO({n})  = {fast_fibo(n)} ({mults} 2x2 matrix multiplications)")


if __name__ == "__main__":
    main()

"""Exponentiation: SlowPower vs Pingala's (divide and conquer) vs Peasant (repeated squaring)
(Erickson, Algorithms, Section 1.10). Computes a^n mod P with P = 1_000_000_007.

Usage: python main.py [A N]   -- computes A^N mod P (N >= 1).
"""
import sys

P = 1_000_000_007
mults = 0  # multiplications performed


def mul(x: int, y: int) -> int:
    global mults
    mults += 1
    return x * y % P


def slow_power(a: int, n: int) -> int:
    x = a
    for _ in range(n - 1):
        x = mul(x, a)
    return x


def pingala_power(a: int, n: int) -> int:
    """a^n = (a^(n/2))^2, times a if n is odd."""
    if n == 1:
        return a
    x = pingala_power(a, n // 2)
    return mul(x, x) if n % 2 == 0 else mul(mul(x, x), a)


def peasant_power(a: int, n: int) -> int:
    """a^n = (a^2)^(n/2), times a if n is odd."""
    if n == 1:
        return a
    if n % 2 == 0:
        return peasant_power(mul(a, a), n // 2)
    return mul(peasant_power(mul(a, a), n // 2), a)


def main() -> None:
    global mults
    print(f"Exponentiation mod {P}")
    cases = [(int(sys.argv[1]), int(sys.argv[2]))] if len(sys.argv) == 3 else [
        (3, 13), (2, 100), (5, 1), (7, 1_000_000), (123456789, P - 1)]
    for a, n in cases:
        mults = 0
        r1 = pingala_power(a % P, n); m1 = mults
        mults = 0
        r2 = peasant_power(a % P, n); m2 = mults
        slow = "skipped"
        if n <= 1_000_000:
            mults = 0
            assert slow_power(a % P, n) == r1
            slow = str(mults)
        print(f"{a}^{n} = {r1} | multiplications: slow {slow}, pingala {m1}, peasant {m2}")
        assert r1 == r2


if __name__ == "__main__":
    main()

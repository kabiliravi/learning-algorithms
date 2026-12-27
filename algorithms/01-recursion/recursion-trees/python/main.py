"""Recursion trees: evaluate T(n) = a T(n/2) + n^c exactly and compare level sums
with the closed form (Erickson, Algorithms, Section 1.7).

Usage: python main.py [K]   -- also checks n = 2^0 .. 2^K (default 20).
"""
import sys

# (a, c, description, closed form as a function of n and k = log2 n)
RECURRENCES = [
    (2, 1, "T(n) = 2 T(n/2) + n    equal levels      -> Theta(n log n)", lambda n, k: n * k + n),
    (1, 1, "T(n) = 1 T(n/2) + n    decreasing levels -> Theta(n)", lambda n, k: 2 * n - 1),
    (2, 2, "T(n) = 2 T(n/2) + n^2  decreasing levels -> Theta(n^2)", lambda n, k: 2 * n * n - n),
    (4, 1, "T(n) = 4 T(n/2) + n    increasing levels -> Theta(n^2)", lambda n, k: 2 * n * n - n),
    (3, 1, "T(n) = 3 T(n/2) + n    increasing levels -> Theta(n^lg 3)", lambda n, k: 3 * 3 ** k - 2 * n),
]


def T(a: int, c: int, n: int) -> int:
    """Direct recursive evaluation with T(1) = 1."""
    return 1 if n == 1 else a * T(a, c, n // 2) + n ** c


def level_sums(a: int, c: int, n: int) -> list[int]:
    """Sum of the work at each depth of the recursion tree for T(n)."""
    sums, nodes, size = [], 1, n
    while size > 1:
        sums.append(nodes * size ** c)  # a^d nodes, each doing (n/2^d)^c work
        nodes, size = nodes * a, size // 2
    sums.append(nodes)                  # a^L leaves, each T(1) = 1
    return sums


def main() -> None:
    kmax = int(sys.argv[1]) if len(sys.argv) > 1 else 20
    print("Recursion trees, T(1) = 1, n a power of 2")
    for a, c, desc, closed in RECURRENCES:
        print(desc)
        sums = level_sums(a, c, 16)
        print(f"  level sums for n = 16: {' '.join(map(str, sums))} (total {sum(sums)})")
        ok = all(T(a, c, 1 << k) == closed(1 << k, k) for k in range(kmax + 1))
        print(f"  T(16) = {T(a, c, 16)}; closed form matches for n = 2^0..2^{kmax}: {'yes' if ok else 'no'}")


if __name__ == "__main__":
    main()

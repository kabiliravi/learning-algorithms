"""Peasant multiplication / duplation and mediation (Erickson, Algorithms, Section 0.2).

Usage: python main.py [X Y]   -- X and Y are non-negative integers.
"""
import sys


def peasant_multiply(x: int, y: int, trace: bool = False) -> int:
    """Multiply by halving x and doubling y; add y whenever x is odd."""
    prod = 0
    while x > 0:
        if x % 2 == 1:
            prod += y
        if trace:
            print(f"  x={x:<6} y={y:<8} {'odd -> add' if x % 2 == 1 else 'even'}  prod={prod}")
        x //= 2   # mediation: halve
        y += y    # duplation: double
    return prod


def main() -> None:
    print("Peasant multiplication (duplation and mediation)")
    pairs = [(int(sys.argv[1]), int(sys.argv[2]))] if len(sys.argv) == 3 else [(123, 456), (0, 7), (1, 99), (65535, 65537)]
    for t, (x, y) in enumerate(pairs):
        p = peasant_multiply(x, y, trace=(t == 0))
        print(f"{x} x {y} = {p}")


if __name__ == "__main__":
    main()

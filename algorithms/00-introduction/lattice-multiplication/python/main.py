"""Lattice multiplication (Erickson, Algorithms, Section 0.2).

Usage: python main.py [X Y]   -- X and Y are non-negative decimal integers.
"""
import sys


def lattice_multiply(a: str, b: str) -> str:
    """Multiply two decimal strings digit by digit, as in the lattice method."""
    x = [int(c) for c in reversed(a)]  # x[i] is the digit of 10^i
    y = [int(c) for c in reversed(b)]
    m, n = len(x), len(y)
    z = [0] * (m + n)
    hold = 0
    for k in range(m + n):            # one diagonal of the lattice per output digit
        for i in range(m):
            j = k - i
            if 0 <= j < n:
                hold += x[i] * y[j]
        z[k] = hold % 10
        hold //= 10                     # carry into the next diagonal
    while len(z) > 1 and z[-1] == 0:
        z.pop()
    return "".join(str(d) for d in reversed(z))


def main() -> None:
    print("Lattice multiplication")
    pairs = [(sys.argv[1], sys.argv[2])] if len(sys.argv) == 3 else [("934", "314"), ("1234", "5678"), ("0", "99"), ("99999999999999999999", "99999999999999999999")]
    for a, b in pairs:
        print(f"{a} x {b} = {lattice_multiply(a, b)}")


if __name__ == "__main__":
    main()

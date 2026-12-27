"""Karatsuba fast multiplication on decimal digit arrays (Erickson, Algorithms, Section 1.9).

Usage: python main.py [X Y]   -- multiplies two non-negative decimal integers.
Digits are stored little-endian: d[0] is the ones digit.
"""
import sys

count = 0  # single-digit multiplications performed


def trim(a):
    while len(a) > 1 and a[-1] == 0:
        a.pop()
    return a


def add(a, b):
    out, carry = [], 0
    for i in range(max(len(a), len(b)) + 1):
        s = (a[i] if i < len(a) else 0) + (b[i] if i < len(b) else 0) + carry
        out.append(s % 10)
        carry = s // 10
    return trim(out)


def sub(a, b):
    """a - b, assuming a >= b."""
    out, borrow = [], 0
    for i in range(len(a)):
        s = a[i] - (b[i] if i < len(b) else 0) - borrow
        borrow = 1 if s < 0 else 0
        out.append(s + 10 * borrow)
    return trim(out)


def shift(a, k):
    return [0] * k + a  # multiply by 10^k


def karatsuba(x, y):
    global count
    n = max(len(x), len(y))
    x, y = x + [0] * (n - len(x)), y + [0] * (n - len(y))
    if n == 1:
        count += 1
        p = x[0] * y[0]
        return trim([p % 10, p // 10])
    m = n // 2
    x0, x1, y0, y1 = x[:m], x[m:], y[:m], y[m:]   # x = x1*10^m + x0
    a = karatsuba(x1, y1)
    b = karatsuba(x0, y0)
    c = karatsuba(add(x0, x1), add(y0, y1))
    e = sub(sub(c, a), b)                          # e = x1*y0 + x0*y1
    return add(add(shift(a, 2 * m), shift(e, m)), b)


def to_digits(s):
    return [int(ch) for ch in reversed(s)]


def to_str(d):
    return "".join(str(v) for v in reversed(d))


def main() -> None:
    global count
    print("Karatsuba multiplication")
    pairs = [(sys.argv[1], sys.argv[2])] if len(sys.argv) == 3 else [
        ("1234", "5678"), ("0", "12345"),
        ("3141592653589793238462643383279", "2718281828459045235360287471352")]
    for a, b in pairs:
        count = 0
        p = to_str(karatsuba(to_digits(a), to_digits(b)))
        print(f"{a} x {b} = {p} ({count} digit products)")
    if len(sys.argv) != 3:
        print("digits n | Karatsuba digit products | schoolbook n^2")
        for n in [1, 2, 4, 8, 16, 32, 64, 128, 256]:
            x = [(i * 7 + 3) % 10 for i in range(n)]
            y = [(i * 3 + 1) % 10 for i in range(n)]
            count = 0
            karatsuba(x, y)
            print(f"{n:>8} | {count:>24} | {n * n:>14}")


if __name__ == "__main__":
    main()

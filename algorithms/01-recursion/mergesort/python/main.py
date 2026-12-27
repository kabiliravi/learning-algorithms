"""Mergesort (Erickson, Algorithms, Section 1.4).

Usage: python main.py [N1 N2 ...]   -- sorts the given integers (default: built-in samples).
"""
import sys


def merge(a: list[int], m: int) -> None:
    """Merge the sorted halves a[:m] and a[m:] in place (via a temporary copy)."""
    n = len(a)
    b = [0] * n
    i, j = 0, m
    for k in range(n):
        if j >= n:
            b[k] = a[i]; i += 1
        elif i >= m:
            b[k] = a[j]; j += 1
        elif a[i] <= a[j]:          # <= keeps the sort stable
            b[k] = a[i]; i += 1
        else:
            b[k] = a[j]; j += 1
    a[:] = b


def merge_sort(a: list[int]) -> None:
    if len(a) > 1:
        m = len(a) // 2
        left, right = a[:m], a[m:]
        merge_sort(left)            # recursion fairy sorts each half
        merge_sort(right)
        a[:] = left + right
        merge(a, m)


def main() -> None:
    samples = [[int(x) for x in sys.argv[1:]]] if len(sys.argv) > 1 else [
        [38, 27, 43, 3, 9, 82, 10], [5, 4, 3, 2, 1], [], [42], [3, -1, 3, 0, -1, 2]]
    print("Mergesort")
    for s in samples:
        a = list(s)
        merge_sort(a)
        print(f"{s} -> {a}")


if __name__ == "__main__":
    main()

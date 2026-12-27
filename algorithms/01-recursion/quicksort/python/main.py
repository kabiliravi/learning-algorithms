"""Quicksort with Lomuto-style partition (Erickson, Algorithms, Section 1.5).

Usage: python main.py [N1 N2 ...]   -- sorts the given integers (default: built-in samples).
"""
import sys


def partition(a: list[int], lo: int, hi: int, p: int) -> int:
    """Partition a[lo..hi] around the pivot a[p]; return the pivot's final index."""
    a[p], a[hi] = a[hi], a[p]        # move the pivot to the end
    pivot = a[hi]
    small = lo - 1                   # a[lo..small] < pivot
    for i in range(lo, hi):
        if a[i] < pivot:
            small += 1
            a[small], a[i] = a[i], a[small]
    a[small + 1], a[hi] = a[hi], a[small + 1]
    return small + 1


def quick_sort(a: list[int], lo: int = 0, hi: int | None = None) -> None:
    if hi is None:
        hi = len(a) - 1
    if lo < hi:
        p = lo + (hi - lo) // 2      # choose the middle element as pivot
        r = partition(a, lo, hi, p)
        quick_sort(a, lo, r - 1)
        quick_sort(a, r + 1, hi)


def main() -> None:
    samples = [[int(x) for x in sys.argv[1:]]] if len(sys.argv) > 1 else [
        [38, 27, 43, 3, 9, 82, 10], [5, 4, 3, 2, 1], [], [42], [3, -1, 3, 0, -1, 2]]
    print("Quicksort")
    for s in samples:
        a = list(s)
        quick_sort(a)
        print(f"{s} -> {a}")
    a = [38, 27, 43, 3, 9, 82, 10]
    r = partition(a, 0, len(a) - 1, 0)
    print(f"partition around 38 -> {a}, pivot at index {r}")


if __name__ == "__main__":
    main()

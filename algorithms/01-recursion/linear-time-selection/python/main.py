"""Linear-time selection: Quickselect with median-of-medians pivots
(Blum, Floyd, Pratt, Rivest, Tarjan; Erickson, Algorithms, Section 1.8).

Usage: python main.py K N1 N2 ...   -- prints the K-th smallest (1-based) of the numbers.
"""
import sys

calls = 0  # number of MOMSELECT calls, to show the recursion is shallow


def mom_select(a: list[int], k: int) -> int:
    """Return the k-th smallest element of a (1 <= k <= len(a))."""
    global calls
    calls += 1
    n = len(a)
    if n <= 25:                                   # brute force small inputs
        return sorted(a)[k - 1]
    groups = [sorted(a[i:i + 5]) for i in range(0, n, 5)]
    medians = [g[len(g) // 2] for g in groups]    # median of each block of five
    mom = mom_select(medians, len(medians) // 2)  # median of medians = pivot
    less = [x for x in a if x < mom]
    equal = [x for x in a if x == mom]
    greater = [x for x in a if x > mom]
    if k <= len(less):
        return mom_select(less, k)
    if k <= len(less) + len(equal):
        return mom
    return mom_select(greater, k - len(less) - len(equal))


def main() -> None:
    global calls
    print("Median-of-medians selection")
    if len(sys.argv) > 2:
        k, a = int(sys.argv[1]), [int(x) for x in sys.argv[2:]]
        print(f"{k}-th smallest = {mom_select(a, k)}")
        return
    small = [3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5]
    print(f"{small} by rank: {[mom_select(small, k) for k in range(1, len(small) + 1)]}")
    a = [(i * 7919 + 13) % 10007 for i in range(1000)]
    for k in [1, 250, 500, 501, 1000]:
        calls = 0
        v = mom_select(a, k)
        print(f"n=1000 k={k}: {v} (sorted check {sorted(a)[k - 1]}, {calls} calls)")


if __name__ == "__main__":
    main()

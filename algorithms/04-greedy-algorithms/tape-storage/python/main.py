"""Storing files on tape: greedy order by length / frequency ratio (Erickson, Algorithms, Section 4.1).

Usage: python main.py L1 F1 L2 F2 ...   -- length and access frequency of each file.
"""
import sys
from functools import cmp_to_key


def cost(order: list[int], length: list[int], freq: list[int]) -> int:
    """Total access cost: sum over files k of F[k] * (length of everything up to and including k)."""
    total, pos = 0, 0
    for k in order:
        pos += length[k]
        total += freq[k] * pos
    return total


def greedy_order(length: list[int], freq: list[int]) -> list[int]:
    """Sort by increasing L/F, comparing L[i]*F[j] with L[j]*F[i] to stay in integers."""
    def cmp(i, j):
        a, b = length[i] * freq[j], length[j] * freq[i]
        return -1 if a < b else 1 if a > b else i - j
    return sorted(range(len(length)), key=cmp_to_key(cmp))


def brute_force(length, freq, prefix, used, best):
    """Try every permutation (n! of them) to confirm the greedy order is optimal."""
    n = len(length)
    if len(prefix) == n:
        best[0] = min(best[0], cost(prefix, length, freq))
        return
    for k in range(n):
        if not used[k]:
            used[k] = True
            prefix.append(k)
            brute_force(length, freq, prefix, used, best)
            prefix.pop()
            used[k] = False


def main() -> None:
    print("Storing files on tape")
    if len(sys.argv) > 2:
        v = [int(x) for x in sys.argv[1:]]
        cases = [(v[0::2], v[1::2])]
    else:
        cases = [([8, 3, 5, 2, 7, 4], [1, 1, 1, 1, 1, 1]),   # equal frequencies: sort by length
                 ([8, 3, 5, 2, 7, 4], [9, 1, 4, 1, 6, 2])]   # sort by L/F
    for length, freq in cases:
        n = len(length)
        order = greedy_order(length, freq)
        best = [float("inf")]
        brute_force(length, freq, [], [False] * n, best)
        print(f"lengths {length} frequencies {freq}")
        print(f"  given order cost {cost(list(range(n)), length, freq)}")
        print(f"  greedy order {order} cost {cost(order, length, freq)}; brute-force optimum {best[0]}")


if __name__ == "__main__":
    main()

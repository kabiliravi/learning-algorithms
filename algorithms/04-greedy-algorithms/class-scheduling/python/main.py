"""Scheduling classes (interval scheduling): greedy by earliest finish time
(Erickson, Algorithms, Section 4.2).

Usage: python main.py S1 F1 S2 F2 ...   -- start and finish times of each class (closed intervals).
"""
import sys

DEFAULT = [(1, 4), (3, 5), (0, 6), (5, 7), (3, 9), (5, 9), (6, 10), (8, 11), (8, 12), (2, 14), (12, 16)]


def greedy_schedule(classes: list[tuple[int, int]]) -> list[int]:
    """Repeatedly take the class that finishes first among those compatible with the last one taken."""
    order = sorted(range(len(classes)), key=lambda i: classes[i][1])   # stable sort by finish time
    chosen = []
    for i in order:
        if not chosen or classes[i][0] > classes[chosen[-1]][1]:        # starts after the last one ends
            chosen.append(i)
    return chosen


def brute_force(classes: list[tuple[int, int]]) -> int:
    """Largest set of pairwise disjoint classes, checking all 2^n subsets."""
    n, best = len(classes), 0
    for mask in range(1 << n):
        chosen = sorted((classes[i] for i in range(n) if mask >> i & 1), key=lambda c: c[0])
        if all(chosen[k][0] > chosen[k - 1][1] for k in range(1, len(chosen))):
            best = max(best, len(chosen))
    return best


def main() -> None:
    if len(sys.argv) > 2:
        v = [int(x) for x in sys.argv[1:]]
        classes = list(zip(v[0::2], v[1::2]))
    else:
        classes = DEFAULT
    print("Class scheduling (earliest finish time first)")
    print("classes: " + " ".join(f"{i}:[{s},{f}]" for i, (s, f) in enumerate(classes)))
    chosen = greedy_schedule(classes)
    print("greedy picks: " + " ".join(f"{i}:[{classes[i][0]},{classes[i][1]}]" for i in chosen))
    print(f"greedy count {len(chosen)}, brute-force maximum {brute_force(classes)}")


if __name__ == "__main__":
    main()

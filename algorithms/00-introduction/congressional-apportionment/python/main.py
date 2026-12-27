"""Huntington-Hill congressional apportionment (Erickson, Algorithms, Section 0.3).

Usage: python main.py [R]   -- R = total number of seats (default 30, must be >= number of states).
"""
import math
import sys

STATES = ["Alpha", "Bravo", "Charlie", "Delta", "Echo", "Foxtrot"]
POP = [4802982, 721523, 6392017, 2915918, 37253956, 1052567]


def priority(pop: int, reps: int) -> float:
    """Huntington-Hill priority P / sqrt(r(r+1)) of a state that holds r seats."""
    return pop / math.sqrt(reps * (reps + 1))


def apportion(pop: list[int], seats: int, log: bool = False) -> list[int]:
    n = len(pop)
    rep = [1] * n                     # every state gets its first representative
    for seat in range(n + 1, seats + 1):
        # EXTRACTMAX: a linear scan is a simple priority queue (ties -> lowest index)
        best = 0
        for s in range(1, n):
            if priority(pop[s], rep[s]) > priority(pop[best], rep[best]):
                best = s
        if log:
            print(f"  seat {seat:>2} -> {STATES[best]:<8} priority {math.floor(priority(pop[best], rep[best]))}")
        rep[best] += 1
    return rep


def main() -> None:
    seats = int(sys.argv[1]) if len(sys.argv) > 1 else 30
    print(f"Huntington-Hill apportionment of {seats} seats")
    rep = apportion(POP, seats, log=True)
    total = sum(POP)
    for name, p, r in zip(STATES, POP, rep):
        quota = p * seats * 1000 // total  # exact quota x 1000, integer arithmetic
        print(f"{name:<8} pop {p:>9} quota {quota // 1000}.{quota % 1000:03d} seats {r}")


if __name__ == "__main__":
    main()

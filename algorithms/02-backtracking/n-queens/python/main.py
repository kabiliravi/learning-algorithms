"""N Queens by backtracking (Erickson, Algorithms, Section 2.1).

Usage: python main.py [N]   -- counts solutions for N (default 8) and prints the first one.
"""
import sys


def place_queens(q: list[int], r: int, n: int, solutions: list) -> None:
    """Q[0..r-1] holds legal queens in rows 0..r-1; try every column for row r."""
    if r == n:
        solutions.append(list(q))
        return
    for j in range(n):
        legal = all(q[i] != j and q[i] != j + r - i and q[i] != j - r + i for i in range(r))
        if legal:
            q[r] = j
            place_queens(q, r + 1, n, solutions)


def main() -> None:
    n = int(sys.argv[1]) if len(sys.argv) > 1 else 8
    print("N Queens")
    for k in range(1, 11):
        sols = []
        place_queens([0] * k, 0, k, sols)
        print(f"n={k}: {len(sols)} solutions")
    sols = []
    place_queens([0] * n, 0, n, sols)
    if sols:
        first = sols[0]
        print(f"first solution for n={n} (column of the queen in each row, 1-based): {[c + 1 for c in first]}")
        for c in first:
            print(" ".join("Q" if j == c else "." for j in range(n)))


if __name__ == "__main__":
    main()

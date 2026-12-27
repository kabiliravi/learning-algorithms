"""Satisfiability by brute force: try all 2^n assignments (Erickson, Algorithms, Sections 12.5-12.6).

Usage: python main.py   -- checks two built-in CNF formulas.
Literals are +i for x_i and -i for NOT x_i. SAT is in NP: a satisfying assignment is a
certificate checkable in linear time, yet no algorithm much faster than 2^n is known.
"""

FORMULAS = [
    (4, [[1, -2, 3], [-1, 2], [2, 3, -4], [-3, -1], [4, -2]]),
    (2, [[1, 2], [-1, 2], [1, -2], [-1, -2]]),
]


def show(clauses: list[list[int]]) -> str:
    lit = lambda l: f"x{l}" if l > 0 else f"!x{-l}"
    return " & ".join("(" + " | ".join(lit(l) for l in c) + ")" for c in clauses)


def satisfies(bits: list[int], clauses: list[list[int]]) -> bool:
    return all(any(bits[abs(l)] == (1 if l > 0 else 0) for l in c) for c in clauses)


def main() -> None:
    for n, clauses in FORMULAS:
        print(f"formula over {n} variables: {show(clauses)}")
        count, first = 0, None
        for mask in range(1 << n):
            bits = [0] + [(mask >> (n - i)) & 1 for i in range(1, n + 1)]   # x1 is the high bit
            if satisfies(bits, clauses):
                count += 1
                if first is None:
                    first = bits
        print(f"  {count} of {1 << n} assignments satisfy it")
        if first is None:
            print("  UNSATISFIABLE")
        else:
            print("  first satisfying assignment: " + " ".join(f"x{i}={first[i]}" for i in range(1, n + 1)))


if __name__ == "__main__":
    main()

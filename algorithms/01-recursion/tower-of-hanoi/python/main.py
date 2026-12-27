"""Tower of Hanoi (Erickson, Algorithms, Section 1.3).

Usage: python main.py [N]   -- prints the moves for N disks (default 3).
"""
import sys


def hanoi(n: int, src: str, dst: str, tmp: str, moves: list) -> None:
    """Move disks 1..n from src to dst using tmp; record each move."""
    if n > 0:
        hanoi(n - 1, src, tmp, dst, moves)   # move the n-1 smaller disks out of the way
        moves.append((n, src, dst))          # move the largest disk
        hanoi(n - 1, tmp, dst, src, moves)   # move the smaller disks back on top


def main() -> None:
    n = int(sys.argv[1]) if len(sys.argv) > 1 else 3
    moves = []
    hanoi(n, "A", "C", "B", moves)
    print(f"Tower of Hanoi with {n} disks: {len(moves)} moves")
    for disk, src, dst in moves[:32]:
        print(f"  move disk {disk} from {src} to {dst}")
    if len(moves) > 32:
        print("  ...")
    for k in range(1, 11):
        m = []
        hanoi(k, "A", "C", "B", m)
        print(f"T({k}) = {len(m)} = 2^{k} - 1")


if __name__ == "__main__":
    main()

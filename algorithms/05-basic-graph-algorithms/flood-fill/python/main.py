"""Flood fill as a graph reduction: pixels are vertices, 4-neighbors of the same color are edges
(Erickson, Algorithms, Section 5.7).

Usage: python main.py [ROW COL]   -- fill the region containing pixel (ROW, COL) with '*'.
"""
import sys

IMAGE = [
    "..##......",
    ".#..#..##.",
    ".#..#.#..#",
    "..##..#..#",
    "......#.#.",
    ".###...#..",
]


def flood_fill(img: list[list[str]], r: int, c: int, new: str) -> int:
    """Recolor the 4-connected region of (r, c); returns the number of pixels changed."""
    old = img[r][c]
    if old == new:
        return 0
    rows, cols = len(img), len(img[0])
    stack, changed = [(r, c)], 0
    while stack:                               # whatever-first search on the implicit grid graph
        i, j = stack.pop()
        if 0 <= i < rows and 0 <= j < cols and img[i][j] == old:
            img[i][j] = new
            changed += 1
            stack.extend([(i - 1, j), (i + 1, j), (i, j - 1), (i, j + 1)])
    return changed


def main() -> None:
    seeds = [(int(sys.argv[1]), int(sys.argv[2]), "*")] if len(sys.argv) == 3 else [(1, 2, "*"), (2, 7, "o"), (0, 0, "~")]
    img = [list(row) for row in IMAGE]
    print("Flood fill")
    print("before:")
    for row in img:
        print("  " + "".join(row))
    for r, c, color in seeds:
        n = flood_fill(img, r, c, color)
        print(f"fill ({r},{c}) with '{color}': {n} pixels")
    print("after:")
    for row in img:
        print("  " + "".join(row))


if __name__ == "__main__":
    main()

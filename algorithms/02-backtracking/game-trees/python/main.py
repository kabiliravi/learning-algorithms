"""Game trees: evaluate tic-tac-toe positions by exhaustive backtracking (minimax)
(Erickson, Algorithms, Section 2.2).

Usage: python main.py [BOARD PLAYER]   -- BOARD is 9 chars of X, O or '.', PLAYER is X or O.
"""
import sys

LINES = [(0, 1, 2), (3, 4, 5), (6, 7, 8), (0, 3, 6), (1, 4, 7), (2, 5, 8), (0, 4, 8), (2, 4, 6)]
nodes = 0


def winner(b: list[str]) -> str:
    for x, y, z in LINES:
        if b[x] != "." and b[x] == b[y] == b[z]:
            return b[x]
    return ""


def play(b: list[str], turn: str) -> int:
    """Value of the position for X: +1 X wins, 0 draw, -1 O wins (perfect play)."""
    global nodes
    nodes += 1
    w = winner(b)
    if w:
        return 1 if w == "X" else -1
    if "." not in b:
        return 0
    best = -2 if turn == "X" else 2
    for i in range(9):
        if b[i] == ".":
            b[i] = turn
            v = play(b, "O" if turn == "X" else "X")
            b[i] = "."
            best = max(best, v) if turn == "X" else min(best, v)
    return best


def solve(board: str, turn: str) -> tuple[int, int]:
    """Return (value, best move) for the player to move; the move is -1 if the game is over."""
    global nodes
    b = list(board)
    nodes += 1
    if winner(b) or "." not in b:
        nodes -= 1
        return play(b, turn), -1
    best, move = None, -1
    for i in range(9):
        if b[i] == ".":
            b[i] = turn
            v = play(b, "O" if turn == "X" else "X")
            b[i] = "."
            if best is None or (turn == "X" and v > best) or (turn == "O" and v < best):
                best, move = v, i
    return best, move


def main() -> None:
    global nodes
    print("Tic-tac-toe game tree (board cells 0..8, row by row)")
    cases = [(sys.argv[1], sys.argv[2])] if len(sys.argv) == 3 else [
        (".........", "X"), ("X...O....", "X"), ("XX.OO....", "X"), ("XX.OO....", "O"), ("XOXOXOOXO", "X")]
    names = {1: "X wins", 0: "draw", -1: "O wins"}
    for board, turn in cases:
        nodes = 0
        v, m = solve(board, turn)
        print(f"{board} {turn} to move: {names[v]}, best move {m}, {nodes} positions searched")


if __name__ == "__main__":
    main()

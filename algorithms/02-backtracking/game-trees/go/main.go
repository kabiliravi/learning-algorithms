// Game trees: evaluate tic-tac-toe positions by exhaustive backtracking (minimax)
// (Erickson, Algorithms, Section 2.2).
// Usage: go run main.go [BOARD PLAYER]   -- BOARD is 9 chars of X, O or '.', PLAYER is X or O.
package main

import (
	"fmt"
	"os"
)

var lines = [8][3]int{{0, 1, 2}, {3, 4, 5}, {6, 7, 8}, {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, {0, 4, 8}, {2, 4, 6}}
var nodes int

func winner(b []byte) byte {
	for _, l := range lines {
		if b[l[0]] != '.' && b[l[0]] == b[l[1]] && b[l[1]] == b[l[2]] {
			return b[l[0]]
		}
	}
	return 0
}

func full(b []byte) bool {
	for _, c := range b {
		if c == '.' {
			return false
		}
	}
	return true
}

func other(t byte) byte {
	if t == 'X' {
		return 'O'
	}
	return 'X'
}

// play returns the value for X: +1 X wins, 0 draw, -1 O wins (perfect play).
func play(b []byte, turn byte) int {
	nodes++
	if w := winner(b); w != 0 {
		if w == 'X' {
			return 1
		}
		return -1
	}
	if full(b) {
		return 0
	}
	best := 2
	if turn == 'X' {
		best = -2
	}
	for i := 0; i < 9; i++ {
		if b[i] == '.' {
			b[i] = turn
			v := play(b, other(turn))
			b[i] = '.'
			if (turn == 'X' && v > best) || (turn == 'O' && v < best) {
				best = v
			}
		}
	}
	return best
}

func solve(board string, turn byte) (int, int) {
	b := []byte(board)
	if winner(b) != 0 || full(b) {
		return play(b, turn), -1
	}
	nodes++
	best, move := 0, -1
	for i := 0; i < 9; i++ {
		if b[i] == '.' {
			b[i] = turn
			v := play(b, other(turn))
			b[i] = '.'
			if move == -1 || (turn == 'X' && v > best) || (turn == 'O' && v < best) {
				best, move = v, i
			}
		}
	}
	return best, move
}

func main() {
	fmt.Println("Tic-tac-toe game tree (board cells 0..8, row by row)")
	cases := [][2]string{{".........", "X"}, {"X...O....", "X"}, {"XX.OO....", "X"}, {"XX.OO....", "O"}, {"XOXOXOOXO", "X"}}
	if len(os.Args) == 3 {
		cases = [][2]string{{os.Args[1], os.Args[2]}}
	}
	names := map[int]string{1: "X wins", 0: "draw", -1: "O wins"}
	for _, c := range cases {
		nodes = 0
		v, m := solve(c[0], c[1][0])
		fmt.Printf("%s %s to move: %s, best move %d, %d positions searched\n", c[0], c[1], names[v], m, nodes)
	}
}

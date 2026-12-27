/* Game trees: evaluate tic-tac-toe positions by exhaustive backtracking (minimax)
 * (Erickson, Algorithms, Section 2.2).
 * Usage: gcc -O2 -o main main.c && ./main [BOARD PLAYER]  -- BOARD: 9 chars of X, O or '.'. */
#include <stdio.h>
#include <string.h>

static const int LINES[8][3] = {{0, 1, 2}, {3, 4, 5}, {6, 7, 8}, {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, {0, 4, 8}, {2, 4, 6}};
static long nodes;

static char winner(const char *b) {
    for (int k = 0; k < 8; k++) {
        const int *l = LINES[k];
        if (b[l[0]] != '.' && b[l[0]] == b[l[1]] && b[l[1]] == b[l[2]]) return b[l[0]];
    }
    return 0;
}

static int full(const char *b) { return strchr(b, '.') == NULL; }
static char other(char t) { return t == 'X' ? 'O' : 'X'; }

/* Value for X: +1 X wins, 0 draw, -1 O wins (perfect play). */
static int play(char *b, char turn) {
    nodes++;
    char w = winner(b);
    if (w) return w == 'X' ? 1 : -1;
    if (full(b)) return 0;
    int best = turn == 'X' ? -2 : 2;
    for (int i = 0; i < 9; i++) {
        if (b[i] == '.') {
            b[i] = turn;
            int v = play(b, other(turn));
            b[i] = '.';
            if ((turn == 'X' && v > best) || (turn == 'O' && v < best)) best = v;
        }
    }
    return best;
}

static void solve(const char *board, char turn) {
    char b[10];
    int best = 0, move = -1;
    memcpy(b, board, 9);
    b[9] = '\0';
    nodes = 0;
    if (winner(b) || full(b)) {
        best = play(b, turn);
    } else {
        nodes++;
        for (int i = 0; i < 9; i++) {
            if (b[i] == '.') {
                b[i] = turn;
                int v = play(b, other(turn));
                b[i] = '.';
                if (move == -1 || (turn == 'X' && v > best) || (turn == 'O' && v < best)) { best = v; move = i; }
            }
        }
    }
    printf("%s %c to move: %s, best move %d, %ld positions searched\n", board, turn,
           best == 1 ? "X wins" : best == 0 ? "draw" : "O wins", move, nodes);
}

int main(int argc, char **argv) {
    printf("Tic-tac-toe game tree (board cells 0..8, row by row)\n");
    if (argc == 3) { solve(argv[1], argv[2][0]); return 0; }
    solve(".........", 'X');
    solve("X...O....", 'X');
    solve("XX.OO....", 'X');
    solve("XX.OO....", 'O');
    solve("XOXOXOOXO", 'X');
    return 0;
}

// Game trees: evaluate tic-tac-toe positions by exhaustive backtracking (minimax)
// (Erickson, Algorithms, Section 2.2).
// Usage: java Main.java [BOARD PLAYER]   -- BOARD is 9 chars of X, O or '.', PLAYER is X or O.
public class Main {
    static final int[][] LINES = {{0, 1, 2}, {3, 4, 5}, {6, 7, 8}, {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, {0, 4, 8}, {2, 4, 6}};
    static long nodes = 0;

    static char winner(char[] b) {
        for (int[] l : LINES) if (b[l[0]] != '.' && b[l[0]] == b[l[1]] && b[l[1]] == b[l[2]]) return b[l[0]];
        return 0;
    }

    static boolean full(char[] b) { for (char c : b) if (c == '.') return false; return true; }

    /** Value for X: +1 X wins, 0 draw, -1 O wins (perfect play). */
    static int play(char[] b, char turn) {
        nodes++;
        char w = winner(b);
        if (w != 0) return w == 'X' ? 1 : -1;
        if (full(b)) return 0;
        int best = turn == 'X' ? -2 : 2;
        for (int i = 0; i < 9; i++) {
            if (b[i] == '.') {
                b[i] = turn;
                int v = play(b, turn == 'X' ? 'O' : 'X');
                b[i] = '.';
                best = turn == 'X' ? Math.max(best, v) : Math.min(best, v);
            }
        }
        return best;
    }

    /** Returns {value, best move}; move is -1 if the game is already over. */
    static int[] solve(String board, char turn) {
        char[] b = board.toCharArray();
        if (winner(b) != 0 || full(b)) return new int[] {play(b, turn), -1};
        nodes++;
        int best = 0, move = -1;
        for (int i = 0; i < 9; i++) {
            if (b[i] == '.') {
                b[i] = turn;
                int v = play(b, turn == 'X' ? 'O' : 'X');
                b[i] = '.';
                if (move == -1 || (turn == 'X' && v > best) || (turn == 'O' && v < best)) { best = v; move = i; }
            }
        }
        return new int[] {best, move};
    }

    public static void main(String[] args) {
        System.out.println("Tic-tac-toe game tree (board cells 0..8, row by row)");
        String[][] cases = args.length == 2 ? new String[][] {{args[0], args[1]}} : new String[][] {
            {".........", "X"}, {"X...O....", "X"}, {"XX.OO....", "X"}, {"XX.OO....", "O"}, {"XOXOXOOXO", "X"}};
        for (String[] c : cases) {
            nodes = 0;
            int[] r = solve(c[0], c[1].charAt(0));
            String name = r[0] == 1 ? "X wins" : r[0] == 0 ? "draw" : "O wins";
            System.out.println(c[0] + " " + c[1] + " to move: " + name + ", best move " + r[1] + ", " + nodes + " positions searched");
        }
    }
}

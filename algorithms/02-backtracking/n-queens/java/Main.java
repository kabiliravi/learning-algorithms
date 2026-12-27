// N Queens by backtracking (Erickson, Algorithms, Section 2.1).
// Usage: java Main.java [N]   -- counts solutions for N (default 8) and prints the first one.
import java.util.ArrayList;
import java.util.List;

public class Main {
    /** q[0..r-1] holds legal queens in rows 0..r-1; try every column for row r. */
    static void placeQueens(int[] q, int r, int n, List<int[]> solutions) {
        if (r == n) { solutions.add(q.clone()); return; }
        for (int j = 0; j < n; j++) {
            boolean legal = true;
            for (int i = 0; i < r && legal; i++)
                if (q[i] == j || q[i] == j + r - i || q[i] == j - r + i) legal = false;
            if (legal) { q[r] = j; placeQueens(q, r + 1, n, solutions); }
        }
    }

    public static void main(String[] args) {
        int n = args.length > 0 ? Integer.parseInt(args[0]) : 8;
        System.out.println("N Queens");
        for (int k = 1; k <= 10; k++) {
            List<int[]> sols = new ArrayList<>();
            placeQueens(new int[k], 0, k, sols);
            System.out.println("n=" + k + ": " + sols.size() + " solutions");
        }
        List<int[]> sols = new ArrayList<>();
        placeQueens(new int[n], 0, n, sols);
        if (!sols.isEmpty()) {
            int[] first = sols.get(0);
            StringBuilder cols = new StringBuilder();
            for (int i = 0; i < n; i++) cols.append(i > 0 ? ", " : "").append(first[i] + 1);
            System.out.println("first solution for n=" + n + " (column of the queen in each row, 1-based): [" + cols + "]");
            for (int c : first) {
                StringBuilder row = new StringBuilder();
                for (int j = 0; j < n; j++) row.append(j > 0 ? " " : "").append(j == c ? "Q" : ".");
                System.out.println(row);
            }
        }
    }
}

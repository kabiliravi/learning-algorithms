// Optimal binary search trees by dynamic programming, O(n^3) (Erickson, Algorithms, Section 3.9).
// Usage: java Main.java [F1 F2 ...]   -- access frequencies of keys 1..n in sorted order.
import java.util.Arrays;

public class Main {
    static int[][] cost, root;

    /** Fills cost[i][k] for keys i..k (1-based) and root[i][k], the smallest optimal root. */
    static void optimalBst(int[] f) {
        int n = f.length;
        int[] pre = new int[n + 1];
        for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + f[i]; // F(i, k) = pre[k] - pre[i-1]
        cost = new int[n + 2][n + 2];
        root = new int[n + 2][n + 2];
        for (int d = 0; d < n; d++) // by increasing interval length k - i = d
            for (int i = 1; i + d <= n; i++) {
                int k = i + d, best = Integer.MAX_VALUE, bestR = 0;
                for (int r = i; r <= k; r++) {
                    int c = cost[i][r - 1] + cost[r + 1][k];
                    if (c < best) { best = c; bestR = r; }
                }
                cost[i][k] = pre[k] - pre[i - 1] + best;
                root[i][k] = bestR;
            }
    }

    static String render(int i, int k) {
        if (i > k) return "-";
        int r = root[i][k];
        return i == k ? Integer.toString(r) : r + "(" + render(i, r - 1) + ", " + render(r + 1, k) + ")";
    }

    public static void main(String[] args) {
        System.out.println("Optimal binary search tree (dynamic programming); keys are 1..n");
        int[][] samples = args.length > 0 ? new int[][] {Arrays.stream(args).mapToInt(Integer::parseInt).toArray()}
            : new int[][] {{5, 2, 8, 1, 4, 9, 3}, {1, 1, 1, 1, 1, 1, 1}, {3, 1, 4, 1, 5, 9, 2, 6, 5, 3}, {10}};
        for (int[] f : samples) {
            optimalBst(f);
            System.out.println("frequencies " + Arrays.toString(f) + ": optimal cost " + cost[1][f.length] + ", tree " + render(1, f.length));
        }
        if (args.length == 0) {
            int[] f = new int[60];
            for (int i = 0; i < 60; i++) f[i] = (i * 13) % 17 + 1;
            optimalBst(f);
            System.out.println("n=60: optimal cost " + cost[1][60] + ", root " + root[1][60]);
        }
    }
}

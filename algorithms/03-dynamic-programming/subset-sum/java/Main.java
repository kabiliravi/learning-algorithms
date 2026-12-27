// Subset Sum by dynamic programming, O(nT) time (Erickson, Algorithms, Section 3.8).
// Usage: java Main.java T X1 X2 ...
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class Main {
    /** ss[i][s] is true iff some subset of x[i..] sums to s. Returns one subset or null. */
    static List<Integer> subsetSum(int[] x, int t) {
        int n = x.length;
        boolean[][] ss = new boolean[n + 1][t + 1];
        ss[n][0] = true;
        for (int i = n - 1; i >= 0; i--) // row i depends only on row i+1
            for (int s = 0; s <= t; s++) ss[i][s] = ss[i + 1][s] || (s >= x[i] && ss[i + 1][s - x[i]]);
        if (!ss[0][t]) return null;
        List<Integer> subset = new ArrayList<>();
        for (int i = 0, s = t; i < n; i++) // reconstruct, preferring to include x[i]
            if (s >= x[i] && ss[i + 1][s - x[i]]) { subset.add(x[i]); s -= x[i]; }
        return subset;
    }

    public static void main(String[] args) {
        System.out.println("Subset sum (dynamic programming)");
        int[] x = {8, 6, 7, 5, 3, 10, 9};
        int[][] xs = {x, x, x, x, x, {}};
        int[] ts = {15, 5, 4, 48, 49, 0};
        if (args.length > 1) {
            xs = new int[][] {Arrays.stream(args).skip(1).mapToInt(Integer::parseInt).toArray()};
            ts = new int[] {Integer.parseInt(args[0])};
        }
        for (int c = 0; c < ts.length; c++) {
            List<Integer> s = subsetSum(xs[c], ts[c]);
            System.out.println("X=" + Arrays.toString(xs[c]) + " T=" + ts[c] + ": " + (s == null ? "no subset" : s.toString()));
        }
        if (args.length <= 1) {
            int[] big = new int[40];
            for (int i = 0; i < 40; i++) big[i] = (i * 37) % 101 + 1;
            for (int t : new int[] {1000, 2023}) {
                List<Integer> s = subsetSum(big, t);
                String shown = s == null ? "no subset" : s.size() + " elements, sum " + s.stream().mapToInt(Integer::intValue).sum();
                System.out.println("n=40 T=" + t + ": " + shown + " (" + 41 * (t + 1) + " table cells)");
            }
        }
    }
}

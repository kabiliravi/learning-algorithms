// Subset Sum by backtracking (Erickson, Algorithms, Section 2.3).
// Usage: java Main.java T X1 X2 ...   -- is there a subset of the X's that sums to T?
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class Main {
    static long calls = 0;

    /** Return a subset of x[i..] summing to t, or null. Elements are positive. */
    static List<Integer> subsetSum(int[] x, int i, int t) {
        calls++;
        if (t == 0) return new ArrayList<>();
        if (t < 0 || i == x.length) return null;
        List<Integer> with = subsetSum(x, i + 1, t - x[i]); // include x[i] ...
        if (with != null) { with.add(0, x[i]); return with; }
        return subsetSum(x, i + 1, t); // ... or exclude it
    }

    public static void main(String[] args) {
        System.out.println("Subset sum (backtracking)");
        int[] x = {8, 6, 7, 5, 3, 10, 9};
        int[][] xs = {x, x, x, x, x, {}};
        int[] ts = {15, 5, 4, 48, 49, 0};
        if (args.length > 1) {
            xs = new int[][] {Arrays.stream(args).skip(1).mapToInt(Integer::parseInt).toArray()};
            ts = new int[] {Integer.parseInt(args[0])};
        }
        for (int c = 0; c < ts.length; c++) {
            calls = 0;
            List<Integer> s = subsetSum(xs[c], 0, ts[c]);
            System.out.println("X=" + Arrays.toString(xs[c]) + " T=" + ts[c] + ": " + (s == null ? "no subset" : s.toString()) + " (" + calls + " calls)");
        }
    }
}

// Longest increasing subsequence by backtracking, two formulations
// (Erickson, Algorithms, Sections 2.6 and 2.7).
// Usage: java Main.java [N1 N2 ...]   -- length of the LIS of the given integers.
import java.util.Arrays;

public class Main {
    static long calls = 0;

    /** 'Is this next?': LIS of a[j..] whose elements all exceed a[i] (i = -1 means -infinity). */
    static int lisBigger(int[] a, int i, int j) {
        calls++;
        if (j == a.length) return 0;
        int skip = lisBigger(a, i, j + 1);
        if (i == -1 || a[j] > a[i]) return Math.max(skip, 1 + lisBigger(a, j, j + 1));
        return skip;
    }

    /** 'What's next?': length of the longest increasing subsequence that starts with a[i]. */
    static int lisFirst(int[] a, int i) {
        calls++;
        int best = 0;
        for (int j = i + 1; j < a.length; j++) if (i == -1 || a[j] > a[i]) best = Math.max(best, lisFirst(a, j));
        return 1 + best;
    }

    public static void main(String[] args) {
        System.out.println("Longest increasing subsequence (backtracking)");
        int[][] samples = args.length > 0 ? new int[][] {Arrays.stream(args).mapToInt(Integer::parseInt).toArray()}
            : new int[][] {{3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5, 8, 9, 7}, {5, 4, 3, 2, 1}, {1, 2, 3, 4, 5, 6, 7, 8}, {7}, {}};
        for (int[] a : samples) {
            calls = 0;
            int x = lisBigger(a, -1, 0);
            long c1 = calls;
            calls = 0;
            int y = lisFirst(a, -1) - 1; // the -infinity sentinel is not part of the answer
            long c2 = calls;
            System.out.println(Arrays.toString(a) + ": LIS length " + x + " (is-this-next " + c1 + " calls) = " + y + " (what's-next " + c2 + " calls)");
        }
    }
}

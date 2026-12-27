// Longest increasing subsequence by dynamic programming, both recurrences
// (Erickson, Algorithms, Section 3.6).
// Usage: java Main.java [N1 N2 ...]
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class Main {
    static long[] withSentinel(int[] a) { // b[0] = -infinity, b[1..n] = a
        long[] b = new long[a.length + 1];
        b[0] = Long.MIN_VALUE;
        for (int i = 0; i < a.length; i++) b[i + 1] = a[i];
        return b;
    }

    /** First recurrence ('is this next?') over all O(n^2) pairs i < j. */
    static int lisBiggerTable(int[] a) {
        long[] b = withSentinel(a);
        int n = a.length;
        int[][] t = new int[n + 1][n + 2];
        for (int j = n; j >= 1; j--) // fill columns right to left
            for (int i = 0; i < j; i++) {
                int skip = t[i][j + 1];
                t[i][j] = b[i] < b[j] ? Math.max(skip, 1 + t[j][j + 1]) : skip;
            }
        return t[0][1];
    }

    /** Second recurrence ('what's next?'); returns the length and fills seq with one LIS. */
    static int lisFirstTable(int[] a, List<Long> seq) {
        long[] b = withSentinel(a);
        int n = a.length;
        int[] first = new int[n + 1];
        for (int i = n; i >= 0; i--) {
            int best = 0;
            for (int j = i + 1; j <= n; j++) if (b[j] > b[i]) best = Math.max(best, first[j]);
            first[i] = 1 + best;
        }
        for (int i = 0; first[i] > 1;) {
            int j = i + 1;
            while (!(b[j] > b[i] && first[j] == first[i] - 1)) j++;
            seq.add(b[j]);
            i = j;
        }
        return first[0] - 1;
    }

    public static void main(String[] args) {
        System.out.println("Longest increasing subsequence (dynamic programming)");
        int[][] samples = args.length > 0 ? new int[][] {Arrays.stream(args).mapToInt(Integer::parseInt).toArray()}
            : new int[][] {{3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5, 8, 9, 7}, {5, 4, 3, 2, 1}, {1, 2, 3, 4, 5, 6, 7, 8}, {7}, {}};
        for (int[] a : samples) {
            List<Long> seq = new ArrayList<>();
            int y = lisFirstTable(a, seq);
            System.out.println(Arrays.toString(a) + ": LIS length " + lisBiggerTable(a) + " = " + y + ", one LIS: " + seq);
        }
        if (args.length == 0) {
            int[] a = new int[1000];
            for (int i = 0; i < 1000; i++) a[i] = (i * 7919 + 13) % 10007;
            List<Long> seq = new ArrayList<>();
            int y = lisFirstTable(a, seq);
            System.out.println("n=1000 pseudo-random: LIS length " + lisBiggerTable(a) + " = " + y + ", starts " + seq.subList(0, 5));
        }
    }
}

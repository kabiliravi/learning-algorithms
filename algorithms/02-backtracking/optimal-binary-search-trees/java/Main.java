// Optimal binary search trees by backtracking (Erickson, Algorithms, Section 2.8).
// Usage: java Main.java [F1 F2 ...]   -- access frequencies of keys 1..n in sorted order.
import java.util.Arrays;

public class Main {
    static long calls = 0;

    /** Minimum total cost sum f[x] * depth(x) of a BST on keys i..k (0-based, inclusive). */
    static int optCost(int[] f, int i, int k) {
        calls++;
        if (i > k) return 0;
        int total = 0;
        for (int x = i; x <= k; x++) total += f[x]; // every key is one level deeper than the root
        int best = Integer.MAX_VALUE;
        for (int r = i; r <= k; r++) best = Math.min(best, optCost(f, i, r - 1) + optCost(f, r + 1, k));
        return total + best;
    }

    public static void main(String[] args) {
        System.out.println("Optimal binary search tree (backtracking)");
        int[][] samples = args.length > 0 ? new int[][] {Arrays.stream(args).mapToInt(Integer::parseInt).toArray()}
            : new int[][] {{5, 2, 8, 1, 4, 9, 3}, {1, 1, 1, 1, 1, 1, 1}, {3, 1, 4, 1, 5, 9, 2, 6, 5, 3}, {10}};
        for (int[] f : samples) {
            calls = 0;
            int c = optCost(f, 0, f.length - 1);
            System.out.println("frequencies " + Arrays.toString(f) + ": optimal cost " + c + " (" + calls + " calls)");
        }
    }
}

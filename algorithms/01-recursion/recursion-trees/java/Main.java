// Recursion trees: evaluate T(n) = a T(n/2) + n^c exactly and compare level sums
// with the closed form (Erickson, Algorithms, Section 1.7).
// Usage: java Main.java [K]   -- also checks n = 2^0 .. 2^K (default 20).
import java.util.ArrayList;
import java.util.List;
import java.util.function.LongBinaryOperator;

public class Main {
    record Recurrence(long a, long c, String desc, LongBinaryOperator closed) {}

    static long pow(long x, long e) { long r = 1; while (e-- > 0) r *= x; return r; }

    /** Direct recursive evaluation with T(1) = 1. */
    static long T(long a, long c, long n) { return n == 1 ? 1 : a * T(a, c, n / 2) + pow(n, c); }

    /** Work at each depth of the recursion tree. */
    static List<Long> levelSums(long a, long c, long n) {
        List<Long> sums = new ArrayList<>();
        long nodes = 1, size = n;
        while (size > 1) { sums.add(nodes * pow(size, c)); nodes *= a; size /= 2; }
        sums.add(nodes); // a^L leaves, each T(1) = 1
        return sums;
    }

    public static void main(String[] args) {
        int kmax = args.length > 0 ? Integer.parseInt(args[0]) : 20;
        Recurrence[] recs = {
            new Recurrence(2, 1, "T(n) = 2 T(n/2) + n    equal levels      -> Theta(n log n)", (n, k) -> n * k + n),
            new Recurrence(1, 1, "T(n) = 1 T(n/2) + n    decreasing levels -> Theta(n)", (n, k) -> 2 * n - 1),
            new Recurrence(2, 2, "T(n) = 2 T(n/2) + n^2  decreasing levels -> Theta(n^2)", (n, k) -> 2 * n * n - n),
            new Recurrence(4, 1, "T(n) = 4 T(n/2) + n    increasing levels -> Theta(n^2)", (n, k) -> 2 * n * n - n),
            new Recurrence(3, 1, "T(n) = 3 T(n/2) + n    increasing levels -> Theta(n^lg 3)", (n, k) -> 3 * pow(3, k) - 2 * n),
        };
        System.out.println("Recursion trees, T(1) = 1, n a power of 2");
        for (Recurrence r : recs) {
            System.out.println(r.desc());
            List<Long> sums = levelSums(r.a(), r.c(), 16);
            StringBuilder sb = new StringBuilder();
            long total = 0;
            for (long s : sums) { if (sb.length() > 0) sb.append(' '); sb.append(s); total += s; }
            System.out.println("  level sums for n = 16: " + sb + " (total " + total + ")");
            boolean ok = true;
            for (int k = 0; k <= kmax; k++) if (T(r.a(), r.c(), 1L << k) != r.closed().applyAsLong(1L << k, k)) ok = false;
            System.out.println("  T(16) = " + T(r.a(), r.c(), 16) + "; closed form matches for n = 2^0..2^" + kmax + ": " + (ok ? "yes" : "no"));
        }
    }
}

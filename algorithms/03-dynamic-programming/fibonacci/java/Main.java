// Fibonacci numbers: backtracking vs memoization vs dynamic programming vs matrix powers
// (Erickson, Algorithms, Sections 3.1 and 3.2).
// Usage: java Main.java [N]   -- 0 <= N <= 92 so F(N) fits in a long.
import java.util.HashMap;
import java.util.Map;

public class Main {
    static long calls = 0, mults = 0;

    static long recFibo(int n) { calls++; return n < 2 ? n : recFibo(n - 1) + recFibo(n - 2); }

    static long memFibo(int n, Map<Integer, Long> memo) {
        if (n < 2) return n;
        Long v = memo.get(n);
        if (v == null) { v = memFibo(n - 1, memo) + memFibo(n - 2, memo); memo.put(n, v); }
        return v;
    }

    static long iterFibo(int n) {
        long[] f = new long[n + 2];
        f[1] = 1;
        for (int i = 2; i <= n; i++) f[i] = f[i - 1] + f[i - 2];
        return f[n];
    }

    static long iterFibo2(int n) { // remember only the last two values
        long prev = 1, curr = 0;
        for (int i = 0; i < n; i++) { long next = prev + curr; prev = curr; curr = next; }
        return curr;
    }

    static long[][] matMul(long[][] a, long[][] b) {
        mults++;
        return new long[][] {{a[0][0] * b[0][0] + a[0][1] * b[1][0], a[0][0] * b[0][1] + a[0][1] * b[1][1]},
            {a[1][0] * b[0][0] + a[1][1] * b[1][0], a[1][0] * b[0][1] + a[1][1] * b[1][1]}};
    }

    /** m^n for n >= 1 by repeated squaring. */
    static long[][] matPow(long[][] m, int n) {
        if (n == 1) return m;
        long[][] half = matPow(m, n / 2), sq = matMul(half, half);
        return n % 2 == 0 ? sq : matMul(sq, m);
    }

    /** [[0,1],[1,1]]^n = [[F(n-1), F(n)], [F(n), F(n+1)]]. */
    static long fastFibo(int n) { return n == 0 ? 0 : matPow(new long[][] {{0, 1}, {1, 1}}, n)[0][1]; }

    public static void main(String[] args) {
        int n = args.length > 0 ? Integer.parseInt(args[0]) : 90;
        System.out.println("Fibonacci numbers");
        System.out.println("   n | F(n)  | RECFIBO calls");
        for (int k : new int[] {0, 1, 2, 5, 10, 15, 20, 25}) {
            calls = 0;
            long f = recFibo(k);
            System.out.printf("%4d | %-5d | %d%n", k, f, calls);
        }
        Map<Integer, Long> memo = new HashMap<>();
        long v = memFibo(n, memo);
        System.out.println("MEMFIBO(" + n + ")   = " + v + " (" + memo.size() + " memo entries)");
        System.out.println("ITERFIBO(" + n + ")  = " + iterFibo(n));
        System.out.println("ITERFIBO2(" + n + ") = " + iterFibo2(n));
        mults = 0;
        long f = fastFibo(n);
        System.out.println("FASTFIBO(" + n + ")  = " + f + " (" + mults + " 2x2 matrix multiplications)");
    }
}

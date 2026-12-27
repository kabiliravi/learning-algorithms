// Exponentiation: SlowPower vs Pingala's (divide and conquer) vs Peasant (repeated squaring)
// (Erickson, Algorithms, Section 1.10). Computes a^n mod P with P = 1_000_000_007.
// Usage: java Main.java [A N]   -- computes A^N mod P (N >= 1).
public class Main {
    static final long P = 1_000_000_007L;
    static long mults = 0; // multiplications performed

    static long mul(long x, long y) { mults++; return x * y % P; }

    static long slowPower(long a, long n) {
        long x = a;
        for (long i = 1; i < n; i++) x = mul(x, a);
        return x;
    }

    /** a^n = (a^(n/2))^2, times a if n is odd. */
    static long pingalaPower(long a, long n) {
        if (n == 1) return a;
        long x = pingalaPower(a, n / 2);
        return n % 2 == 0 ? mul(x, x) : mul(mul(x, x), a);
    }

    /** a^n = (a^2)^(n/2), times a if n is odd. */
    static long peasantPower(long a, long n) {
        if (n == 1) return a;
        if (n % 2 == 0) return peasantPower(mul(a, a), n / 2);
        return mul(peasantPower(mul(a, a), n / 2), a);
    }

    public static void main(String[] args) {
        System.out.println("Exponentiation mod " + P);
        long[][] cases = args.length == 2 ? new long[][] {{Long.parseLong(args[0]), Long.parseLong(args[1])}}
            : new long[][] {{3, 13}, {2, 100}, {5, 1}, {7, 1_000_000}, {123456789, P - 1}};
        for (long[] c : cases) {
            long a = c[0], n = c[1];
            mults = 0;
            long r1 = pingalaPower(a % P, n), m1 = mults;
            mults = 0;
            long r2 = peasantPower(a % P, n), m2 = mults;
            String slow = "skipped";
            if (n <= 1_000_000) {
                mults = 0;
                if (slowPower(a % P, n) != r1) throw new AssertionError("mismatch");
                slow = Long.toString(mults);
            }
            if (r1 != r2) throw new AssertionError("mismatch");
            System.out.println(a + "^" + n + " = " + r1 + " | multiplications: slow " + slow + ", pingala " + m1 + ", peasant " + m2);
        }
    }
}

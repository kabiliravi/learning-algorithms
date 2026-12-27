// Peasant multiplication / duplation and mediation (Erickson, Algorithms, Section 0.2).
// Usage: java Main.java [X Y]   -- X and Y are non-negative integers.
public class Main {
    static long peasantMultiply(long x, long y, boolean trace) {
        long prod = 0;
        while (x > 0) {
            boolean odd = x % 2 == 1;
            if (odd) prod += y;
            if (trace) System.out.printf("  x=%-6d y=%-8d %s  prod=%d%n", x, y, odd ? "odd -> add" : "even", prod);
            x /= 2; // mediation: halve
            y += y; // duplation: double
        }
        return prod;
    }

    public static void main(String[] args) {
        System.out.println("Peasant multiplication (duplation and mediation)");
        long[][] pairs = args.length == 2 ? new long[][] {{Long.parseLong(args[0]), Long.parseLong(args[1])}}
            : new long[][] {{123, 456}, {0, 7}, {1, 99}, {65535, 65537}};
        for (int t = 0; t < pairs.length; t++) {
            long p = peasantMultiply(pairs[t][0], pairs[t][1], t == 0);
            System.out.println(pairs[t][0] + " x " + pairs[t][1] + " = " + p);
        }
    }
}

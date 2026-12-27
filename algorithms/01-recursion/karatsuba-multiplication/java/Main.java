// Karatsuba fast multiplication on decimal digit arrays (Erickson, Algorithms, Section 1.9).
// Usage: java Main.java [X Y]   -- multiplies two non-negative decimal integers.
// Digits are stored little-endian: d[0] is the ones digit.
import java.util.Arrays;

public class Main {
    static int count = 0; // single-digit multiplications performed

    static int[] trim(int[] a) {
        int n = a.length;
        while (n > 1 && a[n - 1] == 0) n--;
        return Arrays.copyOf(a, n);
    }

    static int at(int[] a, int i) { return i < a.length ? a[i] : 0; }

    static int[] add(int[] a, int[] b) {
        int n = Math.max(a.length, b.length) + 1, carry = 0;
        int[] out = new int[n];
        for (int i = 0; i < n; i++) {
            int s = at(a, i) + at(b, i) + carry;
            out[i] = s % 10;
            carry = s / 10;
        }
        return trim(out);
    }

    /** a - b, assuming a >= b. */
    static int[] sub(int[] a, int[] b) {
        int[] out = new int[a.length];
        int borrow = 0;
        for (int i = 0; i < a.length; i++) {
            int s = a[i] - at(b, i) - borrow;
            borrow = s < 0 ? 1 : 0;
            out[i] = s + 10 * borrow;
        }
        return trim(out);
    }

    static int[] shift(int[] a, int k) { // multiply by 10^k
        int[] out = new int[a.length + k];
        System.arraycopy(a, 0, out, k, a.length);
        return out;
    }

    static int[] karatsuba(int[] x, int[] y) {
        int n = Math.max(x.length, y.length);
        x = Arrays.copyOf(x, n);
        y = Arrays.copyOf(y, n);
        if (n == 1) {
            count++;
            int p = x[0] * y[0];
            return trim(new int[] {p % 10, p / 10});
        }
        int m = n / 2; // x = x1*10^m + x0
        int[] x0 = Arrays.copyOfRange(x, 0, m), x1 = Arrays.copyOfRange(x, m, n);
        int[] y0 = Arrays.copyOfRange(y, 0, m), y1 = Arrays.copyOfRange(y, m, n);
        int[] a = karatsuba(x1, y1);
        int[] b = karatsuba(x0, y0);
        int[] c = karatsuba(add(x0, x1), add(y0, y1));
        int[] e = sub(sub(c, a), b); // e = x1*y0 + x0*y1
        return add(add(shift(a, 2 * m), shift(e, m)), b);
    }

    static int[] toDigits(String s) {
        int[] d = new int[s.length()];
        for (int i = 0; i < d.length; i++) d[i] = s.charAt(s.length() - 1 - i) - '0';
        return d;
    }

    static String toStr(int[] d) {
        StringBuilder sb = new StringBuilder();
        for (int i = d.length - 1; i >= 0; i--) sb.append(d[i]);
        return sb.toString();
    }

    public static void main(String[] args) {
        System.out.println("Karatsuba multiplication");
        String[][] pairs = args.length == 2 ? new String[][] {{args[0], args[1]}} : new String[][] {
            {"1234", "5678"}, {"0", "12345"}, {"3141592653589793238462643383279", "2718281828459045235360287471352"}};
        for (String[] p : pairs) {
            count = 0;
            String r = toStr(karatsuba(toDigits(p[0]), toDigits(p[1])));
            System.out.println(p[0] + " x " + p[1] + " = " + r + " (" + count + " digit products)");
        }
        if (args.length != 2) {
            System.out.println("digits n | Karatsuba digit products | schoolbook n^2");
            for (int n : new int[] {1, 2, 4, 8, 16, 32, 64, 128, 256}) {
                int[] x = new int[n], y = new int[n];
                for (int i = 0; i < n; i++) { x[i] = (i * 7 + 3) % 10; y[i] = (i * 3 + 1) % 10; }
                count = 0;
                karatsuba(x, y);
                System.out.printf("%8d | %24d | %14d%n", n, count, n * n);
            }
        }
    }
}

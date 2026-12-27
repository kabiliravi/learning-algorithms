// Lattice multiplication (Erickson, Algorithms, Section 0.2).
// Usage: java Main.java [X Y]   -- X and Y are non-negative decimal integers.
public class Main {
    static String latticeMultiply(String a, String b) {
        int m = a.length(), n = b.length();
        int[] x = new int[m], y = new int[n], z = new int[m + n];
        for (int i = 0; i < m; i++) x[i] = a.charAt(m - 1 - i) - '0'; // digit of 10^i
        for (int j = 0; j < n; j++) y[j] = b.charAt(n - 1 - j) - '0';
        long hold = 0;
        for (int k = 0; k < m + n; k++) {          // one diagonal per output digit
            for (int i = 0; i < m; i++) {
                int j = k - i;
                if (j >= 0 && j < n) hold += x[i] * y[j];
            }
            z[k] = (int) (hold % 10);
            hold /= 10;                             // carry into the next diagonal
        }
        int top = m + n - 1;
        while (top > 0 && z[top] == 0) top--;
        StringBuilder sb = new StringBuilder();
        for (int k = top; k >= 0; k--) sb.append(z[k]);
        return sb.toString();
    }

    public static void main(String[] args) {
        System.out.println("Lattice multiplication");
        String[][] pairs = args.length == 2 ? new String[][] {{args[0], args[1]}}
            : new String[][] {{"934", "314"}, {"1234", "5678"}, {"0", "99"}, {"99999999999999999999", "99999999999999999999"}};
        for (String[] p : pairs) System.out.println(p[0] + " x " + p[1] + " = " + latticeMultiply(p[0], p[1]));
    }
}

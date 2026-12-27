// Satisfiability by brute force: try all 2^n assignments (Erickson, Algorithms, Sections 12.5-12.6).
// Usage: java Main.java   -- checks two built-in CNF formulas.
// Literals are +i for x_i and -i for NOT x_i. A satisfying assignment is an NP certificate.
import java.util.ArrayList;
import java.util.List;

public class Main {
    static String lit(int l) { return l > 0 ? "x" + l : "!x" + (-l); }

    static boolean satisfies(int[] bits, int[][] clauses) {
        for (int[] c : clauses) {
            boolean ok = false;
            for (int l : c) if (bits[Math.abs(l)] == (l > 0 ? 1 : 0)) { ok = true; break; }
            if (!ok) return false;
        }
        return true;
    }

    public static void main(String[] args) {
        int[] sizes = {4, 2};
        int[][][] formulas = {
            {{1, -2, 3}, {-1, 2}, {2, 3, -4}, {-3, -1}, {4, -2}},
            {{1, 2}, {-1, 2}, {1, -2}, {-1, -2}}};
        for (int f = 0; f < formulas.length; f++) {
            int n = sizes[f];
            List<String> cs = new ArrayList<>();
            for (int[] c : formulas[f]) {
                List<String> ls = new ArrayList<>();
                for (int l : c) ls.add(lit(l));
                cs.add("(" + String.join(" | ", ls) + ")");
            }
            System.out.println("formula over " + n + " variables: " + String.join(" & ", cs));
            int count = 0;
            int[] first = null;
            for (int mask = 0; mask < (1 << n); mask++) {
                int[] bits = new int[n + 1];
                for (int i = 1; i <= n; i++) bits[i] = (mask >> (n - i)) & 1; // x1 is the high bit
                if (satisfies(bits, formulas[f])) { count++; if (first == null) first = bits; }
            }
            System.out.println("  " + count + " of " + (1 << n) + " assignments satisfy it");
            if (first == null) System.out.println("  UNSATISFIABLE");
            else {
                List<String> as = new ArrayList<>();
                for (int i = 1; i <= n; i++) as.add("x" + i + "=" + first[i]);
                System.out.println("  first satisfying assignment: " + String.join(" ", as));
            }
        }
    }
}

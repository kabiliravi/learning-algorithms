// The reduction 3SAT -> MaxIndependentSet (Erickson, Algorithms, Section 12.7).
// Usage: java Main.java   -- reduces a built-in 3CNF formula and solves the graph by brute force.
// One vertex per literal occurrence; a triangle per clause; an edge between every x and !x.
// The formula is satisfiable iff the graph has an independent set of size k = number of clauses.
import java.util.ArrayList;
import java.util.List;

public class Main {
    static final int N_VARS = 4;
    static final int[][] CLAUSES = {{1, 2, 3}, {2, -3, -4}, {-1, 3, 4}, {1, -2, -4}};

    static String lit(int l) { return l > 0 ? "x" + l : "!x" + (-l); }

    public static void main(String[] args) {
        int k = CLAUSES.length;
        List<Integer> vc = new ArrayList<>(), vl = new ArrayList<>(); // clause and literal of each vertex
        List<String> cs = new ArrayList<>();
        for (int c = 0; c < k; c++) {
            List<String> ls = new ArrayList<>();
            for (int l : CLAUSES[c]) { vc.add(c); vl.add(l); ls.add(lit(l)); }
            cs.add("(" + String.join(" | ", ls) + ")");
        }
        int n = vc.size(), edges = 0;
        boolean[][] adj = new boolean[n][n];
        for (int a = 0; a < n; a++)
            for (int b = a + 1; b < n; b++)
                if (vc.get(a).equals(vc.get(b)) || vl.get(a) == -vl.get(b)) { adj[a][b] = adj[b][a] = true; edges++; }
        System.out.println("3CNF formula: " + String.join(" & ", cs));
        System.out.println("graph: " + n + " vertices (one per literal), " + edges + " edges, target k = " + k);
        int best = -1, bestMask = 0;
        for (int mask = 0; mask < (1 << n); mask++) { // brute-force MaxIndSet
            List<Integer> members = new ArrayList<>();
            for (int v = 0; v < n; v++) if ((mask >> v & 1) == 1) members.add(v);
            boolean independent = true;
            for (int i = 0; i < members.size() && independent; i++)
                for (int j = i + 1; j < members.size(); j++) if (adj[members.get(i)][members.get(j)]) { independent = false; break; }
            if (independent && members.size() > best) { best = members.size(); bestMask = mask; }
        }
        List<Integer> chosen = new ArrayList<>();
        List<String> parts = new ArrayList<>();
        for (int v = 0; v < n; v++) if ((bestMask >> v & 1) == 1) { chosen.add(v); parts.add(lit(vl.get(v)) + " (clause " + vc.get(v) + ")"); }
        System.out.println("maximum independent set has size " + best + ": " + String.join(", ", parts));
        if (best < k) { System.out.println("size < k, so the formula is unsatisfiable"); return; }
        int[] value = new int[N_VARS + 1]; // unmentioned variables: false
        for (int v : chosen) { int l = vl.get(v); value[Math.abs(l)] = l > 0 ? 1 : 0; }
        boolean ok = true;
        for (int[] c : CLAUSES) {
            boolean sat = false;
            for (int l : c) if (value[Math.abs(l)] == (l > 0 ? 1 : 0)) sat = true;
            ok &= sat;
        }
        List<String> as = new ArrayList<>();
        for (int i = 1; i <= N_VARS; i++) as.add("x" + i + "=" + value[i]);
        System.out.println("size = k, so the formula is satisfiable: " + String.join(" ", as) + " (check: " + (ok ? "satisfied" : "NOT satisfied") + ")");
    }
}

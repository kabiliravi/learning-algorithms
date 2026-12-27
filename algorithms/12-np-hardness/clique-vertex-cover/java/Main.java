// Independent set, clique, and vertex cover are the same problem in disguise
// (Erickson, Algorithms, Section 12.9).
// Usage: java Main.java   -- brute-forces all three on a built-in graph.
// S is independent in G <=> S is a clique in the complement <=> V \ S is a vertex cover of G.
import java.util.ArrayList;
import java.util.List;
import java.util.function.IntPredicate;

public class Main {
    static final int N = 7;
    static final int[][] EDGES = {{0, 1}, {0, 2}, {1, 2}, {1, 3}, {2, 4}, {3, 4}, {3, 5}, {4, 6}, {5, 6}, {2, 3}};
    static boolean[][] adj = new boolean[N][N];

    static boolean allPairs(int m, boolean want) {
        for (int a = 0; a < N; a++)
            for (int b = a + 1; b < N; b++)
                if ((m >> a & 1) == 1 && (m >> b & 1) == 1 && adj[a][b] != want) return false;
        return true;
    }

    static boolean cover(int m) {
        for (int[] e : EDGES) if ((m >> e[0] & 1) == 0 && (m >> e[1] & 1) == 0) return false;
        return true;
    }

    static int bestSubset(IntPredicate ok, boolean maximize) {
        int best = -1;
        for (int mask = 0; mask < (1 << N); mask++) {
            if (!ok.test(mask)) continue;
            int s = Integer.bitCount(mask);
            if (best == -1 || (maximize ? s > Integer.bitCount(best) : s < Integer.bitCount(best))) best = mask;
        }
        return best;
    }

    static String fmt(int m) {
        List<String> s = new ArrayList<>();
        for (int v = 0; v < N; v++) if ((m >> v & 1) == 1) s.add(String.valueOf(v));
        return "size " + Integer.bitCount(m) + " [" + String.join(", ", s) + "]";
    }

    public static void main(String[] args) {
        for (int[] e : EDGES) adj[e[0]][e[1]] = adj[e[1]][e[0]] = true;
        IntPredicate independent = m -> allPairs(m, false), clique = m -> allPairs(m, true);
        System.out.println("graph G: V=" + N + ", E=" + EDGES.length + "; complement has " + (N * (N - 1) / 2 - EDGES.length) + " edges");
        int i = bestSubset(independent, true);
        System.out.println("maximum independent set of G:   " + fmt(i));
        System.out.println("maximum clique of complement:   " + fmt(bestSubset(independent, true))); // = independent in G
        System.out.println("minimum vertex cover of G:      " + fmt(bestSubset(Main::cover, false)));
        int comp = ((1 << N) - 1) ^ i;
        System.out.println("V minus the independent set:    " + fmt(comp) + " (is a cover: " + (cover(comp) ? "yes" : "no") + ")");
        System.out.println("maximum clique of G itself:     " + fmt(bestSubset(clique, true)));
    }
}

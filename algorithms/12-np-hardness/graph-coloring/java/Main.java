// 3-coloring by backtracking (Erickson, Algorithms, Section 12.10).
// Usage: java Main.java   -- tries to 3-color three built-in graphs.
// Vertices are colored in index order, colors tried in order 0, 1, 2.
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class Main {
    static final String[] NAMES = {"red", "green", "blue"};
    static List<List<Integer>> adj;
    static int[] color;
    static int n, calls;

    static boolean extend(int v) {
        calls++;
        if (v == n) return true;
        for (int c = 0; c < 3; c++) {
            boolean ok = true;
            for (int w : adj.get(v)) if (color[w] == c) ok = false;
            if (ok) { color[v] = c; if (extend(v + 1)) return true; }
        }
        color[v] = -1;
        return false;
    }

    public static void main(String[] args) {
        String[] names = {"Petersen graph", "K4", "wheel W5 (hub 0 + 5-cycle)"};
        int[] sizes = {10, 4, 6};
        int[][][] graphs = {
            {{0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 0}, {0, 5}, {1, 6}, {2, 7}, {3, 8}, {4, 9}, {5, 7}, {7, 9}, {9, 6}, {6, 8}, {8, 5}},
            {{0, 1}, {0, 2}, {0, 3}, {1, 2}, {1, 3}, {2, 3}},
            {{0, 1}, {0, 2}, {0, 3}, {0, 4}, {0, 5}, {1, 2}, {2, 3}, {3, 4}, {4, 5}, {5, 1}}};
        for (int g = 0; g < graphs.length; g++) {
            n = sizes[g];
            adj = new ArrayList<>();
            for (int v = 0; v < n; v++) adj.add(new ArrayList<>());
            for (int[] e : graphs[g]) { adj.get(e[0]).add(e[1]); adj.get(e[1]).add(e[0]); }
            color = new int[n];
            Arrays.fill(color, -1);
            calls = 0;
            if (!extend(0)) { System.out.println(names[g] + ": NOT 3-colorable (" + calls + " recursive calls)"); continue; }
            System.out.println(names[g] + ": 3-colorable (" + calls + " recursive calls)");
            List<String> parts = new ArrayList<>();
            for (int v = 0; v < n; v++) parts.add(v + "=" + NAMES[color[v]]);
            System.out.println("  " + String.join(", ", parts));
        }
    }
}

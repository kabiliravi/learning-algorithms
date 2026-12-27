// Hamiltonian cycle by backtracking (Erickson, Algorithms, Section 12.11).
// Usage: java Main.java   -- searches two built-in graphs.
// Extends a path from vertex 0, trying neighbors in increasing order, and counts recursive calls.
import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

public class Main {
    static List<List<Integer>> adj;
    static List<Integer> path;
    static boolean[] used;
    static int n, calls;

    static boolean extend() {
        calls++;
        int u = path.get(path.size() - 1);
        if (path.size() == n) return adj.get(u).contains(0); // close the cycle
        for (int v : adj.get(u)) {
            if (used[v]) continue;
            used[v] = true;
            path.add(v);
            if (extend()) return true;
            path.remove(path.size() - 1);
            used[v] = false;
        }
        return false;
    }

    public static void main(String[] args) {
        String[] names = {"cube Q3", "Petersen graph"};
        int[] sizes = {8, 10};
        int[][][] graphs = {
            {{0, 1}, {1, 3}, {3, 2}, {2, 0}, {4, 5}, {5, 7}, {7, 6}, {6, 4}, {0, 4}, {1, 5}, {2, 6}, {3, 7}},
            {{0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 0}, {0, 5}, {1, 6}, {2, 7}, {3, 8}, {4, 9}, {5, 7}, {7, 9}, {9, 6}, {6, 8}, {8, 5}}};
        for (int g = 0; g < graphs.length; g++) {
            n = sizes[g];
            adj = new ArrayList<>();
            for (int v = 0; v < n; v++) adj.add(new ArrayList<>());
            for (int[] e : graphs[g]) { adj.get(e[0]).add(e[1]); adj.get(e[1]).add(e[0]); }
            for (List<Integer> a : adj) Collections.sort(a);
            path = new ArrayList<>();
            path.add(0);
            used = new boolean[n];
            used[0] = true;
            calls = 0;
            if (!extend()) { System.out.println(names[g] + ": no Hamiltonian cycle (" + calls + " recursive calls)"); continue; }
            StringBuilder sb = new StringBuilder();
            for (int v : path) sb.append(v).append(" -> ");
            sb.append(0);
            System.out.println(names[g] + ": Hamiltonian cycle " + sb + " (" + calls + " recursive calls)");
        }
    }
}

// Topological sort of a DAG by reversing the DFS postorder (Erickson, Algorithms, Section 6.3).
// Usage: java Main.java   -- sorts a built-in DAG of tasks with dependencies.
import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

public class Main {
    static final String[] TASKS = {"shop", "chop", "boil", "mix", "serve", "bake", "preheat", "grease"};
    static final int[][] EDGES = {{0, 1}, {0, 2}, {1, 3}, {2, 3}, {3, 4}, {2, 5}, {5, 4}, {6, 5}, {6, 7}, {7, 4}};
    static List<List<Integer>> adj = new ArrayList<>();
    static boolean[] seen;
    static List<Integer> postorder = new ArrayList<>();

    static void dfs(int v) {
        seen[v] = true;
        for (int w : adj.get(v)) if (!seen[w]) dfs(w);
        postorder.add(v); // v finishes after everything it can reach
    }

    public static void main(String[] args) {
        int n = TASKS.length;
        for (int v = 0; v < n; v++) adj.add(new ArrayList<>());
        for (int[] e : EDGES) adj.get(e[0]).add(e[1]);
        seen = new boolean[n];
        for (int v = 0; v < n; v++) if (!seen[v]) dfs(v);
        List<Integer> order = new ArrayList<>(postorder);
        Collections.reverse(order); // every edge u->v has u before v
        int[] position = new int[n];
        StringBuilder names = new StringBuilder("order (names):");
        for (int i = 0; i < n; i++) { position[order.get(i)] = i; names.append(" ").append(TASKS[order.get(i)]); }
        StringBuilder es = new StringBuilder("edges: ");
        boolean ok = true;
        for (int i = 0; i < EDGES.length; i++) {
            es.append(i > 0 ? ", " : "").append(TASKS[EDGES[i][0]]).append("->").append(TASKS[EDGES[i][1]]);
            if (position[EDGES[i][0]] >= position[EDGES[i][1]]) ok = false;
        }
        System.out.println("Topological sort (reverse postorder)");
        System.out.println(es);
        System.out.println("order (vertex ids): " + order);
        System.out.println(names);
        System.out.println("every edge points forward: " + (ok ? "yes" : "no"));
    }
}

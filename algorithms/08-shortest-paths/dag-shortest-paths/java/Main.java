// Single-source shortest paths in a DAG: relax edges in topological order
// (Erickson, Algorithms, Section 8.5). Negative edge weights are fine.
// Usage: java Main.java [S]   -- source vertex S (default 0).
import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

public class Main {
    static final int N = 8;
    static final int[][] EDGES = {{0, 1, 5}, {0, 2, 3}, {1, 2, 2}, {1, 3, 1}, {2, 3, 7}, {2, 4, 4}, {2, 5, 2},
        {3, 4, -1}, {3, 5, 1}, {4, 5, -2}, {6, 0, 1}, {6, 7, 4}};
    static List<List<int[]>> adj = new ArrayList<>();
    static boolean[] seen = new boolean[N];
    static List<Integer> post = new ArrayList<>();

    static void dfs(int v) { // topological order = reverse DFS postorder
        seen[v] = true;
        for (int[] e : adj.get(v)) if (!seen[e[0]]) dfs(e[0]);
        post.add(v);
    }

    public static void main(String[] args) {
        int s = args.length > 0 ? Integer.parseInt(args[0]) : 0;
        for (int v = 0; v < N; v++) adj.add(new ArrayList<>());
        for (int[] e : EDGES) adj.get(e[0]).add(new int[] {e[1], e[2]});
        for (int v = 0; v < N; v++) if (!seen[v]) dfs(v);
        List<Integer> order = new ArrayList<>(post);
        Collections.reverse(order);
        Integer[] dist = new Integer[N]; // null = infinity
        int[] pred = new int[N];
        java.util.Arrays.fill(pred, -1);
        dist[s] = 0;
        for (int u : order) {
            if (dist[u] == null) continue;
            for (int[] e : adj.get(u)) // relax every tense edge out of u
                if (dist[e[0]] == null || dist[u] + e[1] < dist[e[0]]) { dist[e[0]] = dist[u] + e[1]; pred[e[0]] = u; }
        }
        System.out.println("DAG shortest paths from " + s + "; topological order " + order);
        for (int v = 0; v < N; v++) {
            if (dist[v] == null) { System.out.println("  " + v + ": unreachable"); continue; }
            String path = String.valueOf(v);
            for (int x = v; x != s;) { x = pred[x]; path = x + " -> " + path; }
            System.out.printf("  %d: dist %2d, path %s%n", v, dist[v], path);
        }
    }
}

// Breadth-first search: shortest paths in an unweighted directed graph (Erickson, Algorithms, Section 8.4).
// Usage: java Main.java [S]   -- source vertex S (default 0).
import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class Main {
    public static void main(String[] args) {
        final int n = 8;
        int[][] edges = {{0, 1}, {0, 2}, {1, 3}, {2, 3}, {2, 4}, {3, 5}, {4, 5}, {5, 6}, {4, 6}, {6, 0}};
        int s = args.length > 0 ? Integer.parseInt(args[0]) : 0;
        List<List<Integer>> adj = new ArrayList<>();
        for (int v = 0; v < n; v++) adj.add(new ArrayList<>());
        for (int[] e : edges) adj.get(e[0]).add(e[1]);
        int[] dist = new int[n], pred = new int[n]; // -1 = infinity
        Arrays.fill(dist, -1);
        Arrays.fill(pred, -1);
        dist[s] = 0;
        ArrayDeque<Integer> queue = new ArrayDeque<>();
        queue.add(s);
        while (!queue.isEmpty()) {
            int u = queue.poll();
            for (int v : adj.get(u)) if (dist[v] == -1) { dist[v] = dist[u] + 1; pred[v] = u; queue.add(v); }
        }
        System.out.println("BFS shortest paths from " + s + " (V=" + n + ", E=" + edges.length + ")");
        for (int v = 0; v < n; v++) {
            if (dist[v] == -1) { System.out.println("  " + v + ": unreachable"); continue; }
            String path = String.valueOf(v);
            for (int x = v; x != s;) { x = pred[x]; path = x + " -> " + path; }
            System.out.println("  " + v + ": dist " + dist[v] + ", path " + path);
        }
    }
}

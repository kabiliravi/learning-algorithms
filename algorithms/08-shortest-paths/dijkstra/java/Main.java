// Dijkstra's single-source shortest-path algorithm (Erickson, Algorithms, Section 8.6).
// Usage: java Main.java [S]   -- source vertex S (default 0).
// The graph is the shared undirected sample (each edge usable in both directions, all
// weights non-negative). The priority queue is a linear scan; ties go to the smaller vertex.
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class Main {
    public static void main(String[] args) {
        final int n = 7;
        final long INF = Long.MAX_VALUE / 4;
        int[][] edges = {{0, 1, 4}, {0, 2, 1}, {1, 2, 2}, {1, 3, 5}, {2, 3, 8}, {2, 4, 10}, {3, 4, 2}, {3, 5, 6}, {4, 5, 3}, {5, 6, 1}};
        int s = args.length > 0 ? Integer.parseInt(args[0]) : 0;
        List<List<int[]>> adj = new ArrayList<>();
        for (int v = 0; v < n; v++) adj.add(new ArrayList<>());
        for (int[] e : edges) { adj.get(e[0]).add(new int[] {e[1], e[2]}); adj.get(e[1]).add(new int[] {e[0], e[2]}); }
        long[] dist = new long[n];
        int[] pred = new int[n];
        boolean[] done = new boolean[n];
        Arrays.fill(dist, INF);
        Arrays.fill(pred, -1);
        dist[s] = 0;
        System.out.println("Dijkstra from " + s);
        for (int step = 0; step < n; step++) {
            int u = -1;
            for (int x = 0; x < n; x++) if (!done[x] && dist[x] < INF && (u == -1 || dist[x] < dist[u])) u = x; // EXTRACTMIN
            if (u == -1) break;
            done[u] = true;
            List<String> relaxed = new ArrayList<>();
            for (int[] e : adj.get(u)) // relax every tense edge out of u
                if (dist[u] + e[1] < dist[e[0]]) { dist[e[0]] = dist[u] + e[1]; pred[e[0]] = u; relaxed.add(e[0] + ":" + dist[e[0]]); }
            System.out.println("  scan " + u + " (dist " + dist[u] + "); relaxed " + (relaxed.isEmpty() ? "nothing" : String.join(", ", relaxed)));
        }
        System.out.println("shortest path tree:");
        for (int v = 0; v < n; v++) {
            if (dist[v] == INF) { System.out.println("  " + v + ": unreachable"); continue; }
            String path = String.valueOf(v);
            for (int x = v; x != s;) { x = pred[x]; path = x + " -> " + path; }
            System.out.printf("  %d: dist %2d, path %s%n", v, dist[v], path);
        }
    }
}

// Johnson's all-pairs shortest paths: reweight with Bellman-Ford potentials, then run
// Dijkstra from every vertex (Erickson, Algorithms, Section 9.3).
// Usage: java Main.java   -- runs on a built-in directed graph with negative edges.
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class Main {
    static final int N = 5;
    static final long INF = 1L << 40;
    static final int[][] EDGES = {{0, 1, 6}, {0, 2, 7}, {1, 2, 8}, {1, 3, 5}, {1, 4, -4}, {2, 3, -3}, {2, 4, 9}, {3, 1, -2}, {4, 0, 2}, {4, 3, 7}};

    static void show(long[][] d) {
        StringBuilder sb = new StringBuilder("       ");
        for (int v = 0; v < N; v++) sb.append(String.format("%5d", v));
        System.out.println(sb);
        for (int u = 0; u < N; u++) {
            sb = new StringBuilder(String.format("  %3d: ", u));
            for (int v = 0; v < N; v++) sb.append(d[u][v] >= INF / 2 ? String.format("%5s", "inf") : String.format("%5d", d[u][v]));
            System.out.println(sb);
        }
    }

    static long[] potentials() { // Bellman-Ford from a new vertex q with 0-weight edges to every vertex
        long[] h = new long[N];
        for (int r = 0; r < N; r++) for (int[] e : EDGES) if (h[e[0]] + e[2] < h[e[1]]) h[e[1]] = h[e[0]] + e[2];
        for (int[] e : EDGES) if (h[e[0]] + e[2] < h[e[1]]) return null;
        return h;
    }

    static long[] dijkstra(int s, List<List<long[]>> adj) {
        long[] dist = new long[N];
        boolean[] done = new boolean[N];
        Arrays.fill(dist, INF);
        dist[s] = 0;
        for (int step = 0; step < N; step++) {
            int u = -1;
            for (int x = 0; x < N; x++) if (!done[x] && dist[x] < INF && (u == -1 || dist[x] < dist[u])) u = x;
            if (u == -1) break;
            done[u] = true;
            for (long[] e : adj.get(u)) if (dist[u] + e[1] < dist[(int) e[0]]) dist[(int) e[0]] = dist[u] + e[1];
        }
        return dist;
    }

    public static void main(String[] args) {
        System.out.println("Johnson on V=" + N + ", E=" + EDGES.length);
        long[] h = potentials();
        if (h == null) { System.out.println("negative cycle detected"); return; }
        System.out.println("potentials h = " + Arrays.toString(h));
        List<List<long[]>> adj = new ArrayList<>();
        for (int v = 0; v < N; v++) adj.add(new ArrayList<>());
        List<String> rw = new ArrayList<>();
        for (int[] e : EDGES) {
            long w2 = e[2] + h[e[0]] - h[e[1]]; // w'(u->v) = h(u) + w(u->v) - h(v) >= 0
            adj.get(e[0]).add(new long[] {e[1], w2});
            rw.add(e[0] + "->" + e[1] + ":" + e[2] + "=>" + w2);
        }
        System.out.println("reweighted edges: " + String.join(", ", rw));
        long[][] dist = new long[N][];
        for (int s = 0; s < N; s++) {
            long[] d = dijkstra(s, adj);
            for (int v = 0; v < N; v++) if (d[v] < INF) d[v] = d[v] - h[s] + h[v]; // undo the reweighting
            dist[s] = d;
        }
        System.out.println("distances:");
        show(dist);
    }
}

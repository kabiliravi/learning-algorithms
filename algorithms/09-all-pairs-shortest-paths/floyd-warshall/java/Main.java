// Floyd-Warshall all-pairs shortest paths (Erickson, Algorithms, Section 9.8).
// Usage: java Main.java   -- runs on a built-in directed graph with negative edges.
// dist[u][v] after round r = shortest path from u to v whose intermediate vertices are all < r.
public class Main {
    static final int N = 5;
    static final long INF = 1L << 40;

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

    public static void main(String[] args) {
        int[][] edges = {{0, 1, 6}, {0, 2, 7}, {1, 2, 8}, {1, 3, 5}, {1, 4, -4}, {2, 3, -3}, {2, 4, 9}, {3, 1, -2}, {4, 0, 2}, {4, 3, 7}};
        long[][] dist = new long[N][N];
        int[][] next = new int[N][N]; // first hop on a shortest u->v path
        for (int u = 0; u < N; u++) for (int v = 0; v < N; v++) { dist[u][v] = u == v ? 0 : INF; next[u][v] = u == v ? v : -1; }
        for (int[] e : edges) { dist[e[0]][e[1]] = e[2]; next[e[0]][e[1]] = e[1]; }
        for (int r = 0; r < N; r++) // allow r as an intermediate vertex
            for (int u = 0; u < N; u++)
                for (int v = 0; v < N; v++)
                    if (dist[u][r] < INF / 2 && dist[r][v] < INF / 2 && dist[u][r] + dist[r][v] < dist[u][v]) {
                        dist[u][v] = dist[u][r] + dist[r][v];
                        next[u][v] = next[u][r];
                    }
        System.out.println("Floyd-Warshall on V=" + N + ", E=" + edges.length);
        for (int v = 0; v < N; v++) if (dist[v][v] < 0) { System.out.println("negative cycle detected (dist[v][v] < 0)"); return; }
        show(dist);
        for (int[] p : new int[][] {{2, 0}, {3, 4}}) {
            StringBuilder path = new StringBuilder().append(p[0]);
            for (int x = p[0]; x != p[1];) { x = next[x][p[1]]; path.append(" -> ").append(x); }
            System.out.println("path " + p[0] + " ~> " + p[1] + ": " + path + " (length " + dist[p[0]][p[1]] + ")");
        }
    }
}

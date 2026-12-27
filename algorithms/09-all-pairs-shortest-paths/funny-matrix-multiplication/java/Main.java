// All-pairs shortest paths by min-plus ("funny") matrix multiplication with repeated squaring
// (Erickson, Algorithms, Sections 9.6-9.7).
// Usage: java Main.java   -- runs on a built-in directed graph with negative edges.
// D_l[u][v] = shortest walk u ~> v with at most l edges; D_{2l} = D_l (min,+) D_l.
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

    static long[][] funnyMultiply(long[][] a, long[][] b) { // min over x of a[u][x] + b[x][v]
        long[][] c = new long[N][N];
        for (int u = 0; u < N; u++)
            for (int v = 0; v < N; v++) {
                c[u][v] = INF;
                for (int x = 0; x < N; x++)
                    if (a[u][x] < INF / 2 && b[x][v] < INF / 2) c[u][v] = Math.min(c[u][v], a[u][x] + b[x][v]);
            }
        return c;
    }

    public static void main(String[] args) {
        int[][] edges = {{0, 1, 6}, {0, 2, 7}, {1, 2, 8}, {1, 3, 5}, {1, 4, -4}, {2, 3, -3}, {2, 4, 9}, {3, 1, -2}, {4, 0, 2}, {4, 3, 7}};
        long[][] d = new long[N][N];
        for (int u = 0; u < N; u++) for (int v = 0; v < N; v++) d[u][v] = u == v ? 0 : INF;
        for (int[] e : edges) d[e[0]][e[1]] = e[2];
        System.out.println("Min-plus repeated squaring on V=" + N + ", E=" + edges.length);
        System.out.println("D_1 (at most 1 edge):");
        show(d);
        int len = 1;
        while (len < N - 1) {
            d = funnyMultiply(d, d);
            len *= 2;
            System.out.println("D_" + len + " (at most " + len + " edges):");
            show(d);
        }
        System.out.println(len + " >= V-1 = " + (N - 1) + ", so D_" + len + " holds the shortest-path distances");
    }
}

// Vertex-disjoint paths by splitting every vertex into v_in -> v_out with capacity 1
// (Erickson, Algorithms, Section 11.2).
// Usage: java Main.java   -- compares edge-disjoint and vertex-disjoint s->t paths in a built-in graph.
public class Main {
    static final int N = 8, S = 0, T = 7;
    static final int[][] EDGES = {{0, 1}, {0, 2}, {0, 3}, {1, 4}, {2, 4}, {3, 5}, {4, 5}, {4, 6}, {5, 7}, {6, 7}, {4, 7}};

    static int[][] matrix(int n) { return new int[n][n]; }

    /** Edmonds-Karp on a capacity matrix; cap becomes the residual matrix. */
    static int maxFlow(int[][] cap, int s, int t) {
        int n = cap.length, total = 0;
        while (true) {
            int[] parent = new int[n];
            java.util.Arrays.fill(parent, -1);
            parent[s] = s;
            int[] queue = new int[n];
            int head = 0, tail = 0;
            queue[tail++] = s;
            while (head < tail) {
                int u = queue[head++];
                for (int v = 0; v < n; v++) if (cap[u][v] > 0 && parent[v] == -1) { parent[v] = u; queue[tail++] = v; }
            }
            if (parent[t] == -1) return total;
            int b = Integer.MAX_VALUE;
            for (int v = t; v != s; v = parent[v]) b = Math.min(b, cap[parent[v]][v]);
            for (int v = t; v != s; v = parent[v]) { cap[parent[v]][v] -= b; cap[v][parent[v]] += b; }
            total += b;
        }
    }

    /** Vertices reachable from s in the residual graph (the source side of a minimum cut). */
    static boolean[] reachable(int[][] cap, int s) {
        boolean[] reach = new boolean[cap.length];
        java.util.ArrayDeque<Integer> stack = new java.util.ArrayDeque<>();
        reach[s] = true;
        stack.push(s);
        while (!stack.isEmpty()) {
            int u = stack.pop();
            for (int v = 0; v < cap.length; v++) if (cap[u][v] > 0 && !reach[v]) { reach[v] = true; stack.push(v); }
        }
        return reach;
    }

    /** Follows one unit of flow from "from" to "to", consuming it. */
    static java.util.List<Integer> walk(int[][] flow, int from, int to) {
        java.util.List<Integer> path = new java.util.ArrayList<>();
        path.add(from);
        for (int u = from; u != to;) {
            int v = 0;
            while (flow[u][v] <= 0) v++;
            flow[u][v]--;
            path.add(v);
            u = v;
        }
        return path;
    }

    static String join(java.util.List<?> a, String sep) {
        StringBuilder sb = new StringBuilder();
        for (int i = 0; i < a.size(); i++) sb.append(i > 0 ? sep : "").append(a.get(i));
        return sb.toString();
    }

    public static void main(String[] args) {
        int[][] cap = matrix(N);
        for (int[] e : EDGES) cap[e[0]][e[1]] = 1;
        int edgeK = maxFlow(cap, S, T);
        // Split: v_in = v, v_out = v + N. Edge u->v becomes u_out -> v_in; s and t are not limited.
        int big = EDGES.length + 1;
        cap = matrix(2 * N);
        for (int v = 0; v < N; v++) cap[v][v + N] = (v == S || v == T) ? big : 1;
        for (int[] e : EDGES) cap[e[0] + N][e[1]] = 1;
        int vertK = maxFlow(cap, S, T + N);
        System.out.println("Disjoint paths from " + S + " to " + T + " (V=" + N + ", E=" + EDGES.length + ")");
        System.out.println("edge-disjoint paths:   " + edgeK);
        System.out.println("vertex-disjoint paths: " + vertK + " (split graph has " + 2 * N + " vertices)");
        int[][] flow = matrix(N);
        for (int[] e : EDGES) flow[e[0]][e[1]] = cap[e[0] + N][e[1]] == 0 ? 1 : 0; // u_out -> v_in used iff residual 0
        for (int i = 0; i < vertK; i++) System.out.println("  " + join(walk(flow, S, T), " -> "));
    }
}

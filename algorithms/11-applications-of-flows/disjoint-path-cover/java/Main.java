// Minimum disjoint path cover of a DAG via bipartite matching (Erickson, Algorithms, Section 11.5).
// Usage: java Main.java   -- covers a built-in DAG with as few vertex-disjoint paths as possible.
// Split every vertex into v_out (left) and v_in (right); #paths = V - |max matching|.
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class Main {
    static final int N = 8;
    static final int[][] EDGES = {{0, 1}, {0, 2}, {1, 3}, {2, 3}, {3, 4}, {2, 5}, {5, 6}, {4, 7}, {6, 7}, {1, 5}};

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
        int n = 2 * N + 2, s = 2 * N, t = 2 * N + 1; // v_out = v, v_in = N + v
        int[][] cap = matrix(n);
        for (int v = 0; v < N; v++) { cap[s][v] = 1; cap[N + v][t] = 1; }
        for (int[] e : EDGES) cap[e[0]][N + e[1]] = 1;
        int m = maxFlow(cap, s, t);
        int[] succ = new int[N];
        boolean[] hasPred = new boolean[N];
        Arrays.fill(succ, -1);
        for (int[] e : EDGES) if (cap[e[0]][N + e[1]] == 0) { succ[e[0]] = e[1]; hasPred[e[1]] = true; } // matched: v follows u
        System.out.println("Disjoint path cover of a DAG with V=" + N + ", E=" + EDGES.length);
        System.out.println("maximum matching = " + m + ", so minimum number of paths = V - " + m + " = " + (N - m));
        for (int v = 0; v < N; v++) {
            if (hasPred[v]) continue;
            List<Integer> path = new ArrayList<>();
            for (int x = v; x != -1; x = succ[x]) path.add(x);
            System.out.println("  " + join(path, " -> "));
        }
    }
}

// Project selection (maximum-weight closure) via minimum cut (Erickson, Algorithms, Section 11.7).
// Usage: java Main.java   -- picks the most profitable set of projects closed under prerequisites.
// Network: s -> p (profit) if profit > 0, p -> t (cost) if profit < 0, i -> j (inf) if i needs j.
import java.util.ArrayList;
import java.util.List;

public class Main {
    static final String[] NAMES = {"app", "website", "servers", "design", "database", "api", "ads", "license"};
    static final int[] PROFIT = {8, 6, -4, -3, -5, 2, 1, -3};
    static final int[][] NEEDS = {{0, 2}, {0, 3}, {1, 3}, {1, 4}, {5, 4}, {6, 7}}; // (i, j): doing i requires doing j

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
        int k = NAMES.length, s = k, t = k + 1, n = k + 2, big = 1, positive = 0;
        int[][] cap = matrix(n);
        for (int i = 0; i < k; i++) {
            big += Math.abs(PROFIT[i]);
            if (PROFIT[i] > 0) { cap[s][i] = PROFIT[i]; positive += PROFIT[i]; }
            else if (PROFIT[i] < 0) cap[i][t] = -PROFIT[i];
        }
        for (int[] e : NEEDS) cap[e[0]][e[1]] = big;
        int cut = maxFlow(cap, s, t);
        boolean[] reach = reachable(cap, s);
        List<String> items = new ArrayList<>(), deps = new ArrayList<>(), chosen = new ArrayList<>();
        int total = 0;
        for (int i = 0; i < k; i++) {
            items.add(NAMES[i] + "(" + String.format("%+d", PROFIT[i]) + ")");
            if (reach[i]) { chosen.add(NAMES[i]); total += PROFIT[i]; }
        }
        for (int[] e : NEEDS) deps.add(NAMES[e[0]] + " needs " + NAMES[e[1]]);
        System.out.println("Project selection");
        System.out.println("  " + String.join(", ", items));
        System.out.println("  prerequisites: " + String.join(", ", deps));
        System.out.println("positive profit " + positive + " - min cut " + cut + " = best profit " + (positive - cut));
        System.out.println("chosen projects: " + (chosen.isEmpty() ? "none" : String.join(", ", chosen)) + " (profit " + total + ")");
    }
}

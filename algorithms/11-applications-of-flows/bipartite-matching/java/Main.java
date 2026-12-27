// Maximum bipartite matching via maximum flow (Erickson, Algorithms, Section 11.3).
// Usage: java Main.java   -- matches workers to jobs they are qualified for.
// Network: s -> each worker (cap 1), worker -> qualified job (cap 1), each job -> t (cap 1).
import java.util.ArrayList;
import java.util.List;

public class Main {
    static final String[] WORKERS = {"Ana", "Ben", "Cai", "Dee"};
    static final String[] JOBS = {"cook", "driver", "medic", "pilot"};
    static final int[][] CAN_DO = {{0, 0}, {0, 1}, {1, 0}, {2, 0}, {2, 1}, {3, 2}, {3, 3}};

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
        int nl = WORKERS.length, nr = JOBS.length, n = nl + nr + 2, s = 0, t = n - 1; // workers 1..nl, jobs nl+1..
        int[][] cap = matrix(n);
        for (int i = 0; i < nl; i++) cap[s][1 + i] = 1;
        for (int j = 0; j < nr; j++) cap[1 + nl + j][t] = 1;
        for (int[] e : CAN_DO) cap[1 + e[0]][1 + nl + e[1]] = 1;
        int size = maxFlow(cap, s, t);
        System.out.println("Bipartite matching: " + nl + " workers, " + nr + " jobs, " + CAN_DO.length + " qualifications");
        System.out.println("maximum matching size = " + size);
        for (int[] e : CAN_DO) if (cap[1 + e[0]][1 + nl + e[1]] == 0) System.out.println("  " + WORKERS[e[0]] + " -> " + JOBS[e[1]]);
        List<String> unmatched = new ArrayList<>();
        for (int i = 0; i < nl; i++) if (cap[s][1 + i] == 1) unmatched.add(WORKERS[i]);
        System.out.println("unmatched workers: " + (unmatched.isEmpty() ? "none" : String.join(", ", unmatched)));
        // Certificate from the minimum cut: reachable workers A have neighborhood N(A) = reachable jobs.
        boolean[] reach = reachable(cap, s);
        List<String> a = new ArrayList<>(), na = new ArrayList<>();
        for (int i = 0; i < nl; i++) if (reach[1 + i]) a.add(WORKERS[i]);
        for (int j = 0; j < nr; j++) if (reach[1 + nl + j]) na.add(JOBS[j]);
        if (a.size() > na.size())
            System.out.println("Hall violation: {" + String.join(", ", a) + "} can only do {" + String.join(", ", na) + "}, so no perfect matching exists");
        else System.out.println("the matching is perfect");
    }
}

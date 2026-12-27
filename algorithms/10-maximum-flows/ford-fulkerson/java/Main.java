// Ford-Fulkerson maximum flow with depth-first augmenting paths, plus the minimum cut
// read off the final residual graph (Erickson, Algorithms, Sections 10.1-10.4).
// Usage: java Main.java   -- runs on a built-in flow network, s = 0, t = 5.
import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

public class Main {
    static final int N = 6, S = 0, T = 5;
    static final int[][] EDGES = {{0, 1, 16}, {0, 2, 13}, {1, 2, 10}, {2, 1, 4}, {1, 3, 12}, {3, 2, 9}, {2, 4, 14}, {4, 3, 7}, {3, 5, 20}, {4, 5, 4}};
    static int[][] res = new int[N][N]; // residual capacities
    static int[] parent;
    static boolean[] seen;

    static boolean go(int u) {
        seen[u] = true;
        if (u == T) return true;
        for (int v = 0; v < N; v++) if (res[u][v] > 0 && !seen[v]) { parent[v] = u; if (go(v)) return true; }
        return false;
    }

    static List<Integer> dfsPath() { // any s->t path in the residual graph, neighbors in increasing order
        parent = new int[N];
        seen = new boolean[N];
        if (!go(S)) return null;
        List<Integer> path = new ArrayList<>();
        for (int x = T; x != S; x = parent[x]) path.add(x);
        path.add(S);
        Collections.reverse(path);
        return path;
    }

    static String join(List<Integer> a, String sep) {
        StringBuilder sb = new StringBuilder();
        for (int i = 0; i < a.size(); i++) sb.append(i > 0 ? sep : "").append(a.get(i));
        return sb.toString();
    }

    public static void main(String[] args) {
        for (int[] e : EDGES) res[e[0]][e[1]] += e[2];
        System.out.println("Ford-Fulkerson on V=" + N + ", E=" + EDGES.length + ", s=" + S + ", t=" + T);
        int total = 0;
        List<Integer> path;
        while ((path = dfsPath()) != null) {
            int b = Integer.MAX_VALUE;
            for (int i = 0; i + 1 < path.size(); i++) b = Math.min(b, res[path.get(i)][path.get(i + 1)]); // bottleneck
            for (int i = 0; i + 1 < path.size(); i++) { res[path.get(i)][path.get(i + 1)] -= b; res[path.get(i + 1)][path.get(i)] += b; }
            total += b;
            System.out.println("  augment " + join(path, " -> ") + " by " + b + " (flow now " + total + ")");
        }
        System.out.println("maximum flow value |f*| = " + total);
        boolean[] reach = new boolean[N]; // S side = reachable from s in the residual graph
        reach[S] = true;
        ArrayDeque<Integer> stack = new ArrayDeque<>();
        stack.push(S);
        while (!stack.isEmpty()) {
            int u = stack.pop();
            for (int v = 0; v < N; v++) if (res[u][v] > 0 && !reach[v]) { reach[v] = true; stack.push(v); }
        }
        List<Integer> sideS = new ArrayList<>(), sideT = new ArrayList<>();
        for (int v = 0; v < N; v++) (reach[v] ? sideS : sideT).add(v);
        List<String> cut = new ArrayList<>();
        int capSum = 0;
        for (int[] e : EDGES) if (reach[e[0]] && !reach[e[1]]) { cut.add(e[0] + "->" + e[1] + " (cap " + e[2] + ")"); capSum += e[2]; }
        System.out.println("minimum cut: S = " + sideS + ", T = " + sideT);
        System.out.println("  cut edges: " + String.join(", ", cut));
        System.out.println("  cut capacity ||S,T|| = " + capSum);
    }
}

// Baseball elimination via maximum flow (Erickson, Algorithms, Section 11.6).
// Usage: java Main.java   -- tests every team of a built-in division for elimination.
// Network: s -> game{i,j} (g_ij) -> i, j (inf); team i -> t (W[x] + R[x] - W[i]).
import java.util.ArrayList;
import java.util.List;

public class Main {
    static final String[] TEAMS = {"NewYork", "Baltimore", "Boston", "Toronto", "Detroit"};
    static final int[] WINS = {75, 71, 69, 63, 49}, LEFT = {28, 28, 27, 27, 27};
    static final int[][] GAMES = {{0, 3, 8, 7, 3}, {3, 0, 2, 7, 7}, {8, 2, 0, 0, 3}, {7, 7, 0, 0, 3}, {3, 7, 3, 3, 0}};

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

    static void check(int x) {
        int k = TEAMS.length, best = WINS[x] + LEFT[x];
        String name = String.format("%-9s", TEAMS[x]);
        for (int i = 0; i < k; i++)
            if (WINS[i] > best) { System.out.println("  " + name + " eliminated trivially: " + TEAMS[i] + " already has " + WINS[i] + " > " + best + " wins"); return; }
        List<Integer> others = new ArrayList<>();
        for (int i = 0; i < k; i++) if (i != x) others.add(i);
        List<int[]> pairs = new ArrayList<>();
        for (int a = 0; a < others.size(); a++)
            for (int b = a + 1; b < others.size(); b++) if (GAMES[others.get(a)][others.get(b)] > 0) pairs.add(new int[] {others.get(a), others.get(b)});
        int n = 2 + pairs.size() + k, s = 0, t = n - 1, base = 1 + pairs.size(), big = 1, needed = 0;
        for (int l : LEFT) big += l;
        int[][] cap = matrix(n);
        for (int g = 0; g < pairs.size(); g++) {
            int i = pairs.get(g)[0], j = pairs.get(g)[1];
            cap[s][1 + g] = GAMES[i][j];
            cap[1 + g][base + i] = big;
            cap[1 + g][base + j] = big;
            needed += GAMES[i][j];
        }
        for (int i : others) cap[base + i][t] = best - WINS[i];
        int flow = maxFlow(cap, s, t);
        if (flow == needed) { System.out.println("  " + name + " can still win (max " + best + " wins; all " + needed + " other games fit)"); return; }
        boolean[] reach = reachable(cap, s); // certificate: teams on the source side of the minimum cut
        List<Integer> group = new ArrayList<>();
        List<String> names = new ArrayList<>();
        int w = 0, g = 0;
        for (int i : others) if (reach[base + i]) { group.add(i); names.add(TEAMS[i]); w += WINS[i]; }
        for (int a = 0; a < group.size(); a++) for (int b = a + 1; b < group.size(); b++) g += GAMES[group.get(a)][group.get(b)];
        System.out.println("  " + name + " eliminated (max " + best + " wins; flow " + flow + " < " + needed + " games)");
        System.out.println("            certificate {" + String.join(", ", names) + "}: " + w + " wins + " + g + " games = " + (w + g)
            + " > " + group.size() + " x " + best + " = " + group.size() * best);
    }

    public static void main(String[] args) {
        System.out.println("Baseball elimination");
        for (int x = 0; x < TEAMS.length; x++) check(x);
    }
}

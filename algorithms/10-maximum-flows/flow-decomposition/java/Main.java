// Flow decomposition: every (s,t)-flow is a sum of at most E path flows and cycle flows
// (Erickson, Algorithms, Section 10.5).
// Usage: java Main.java   -- decomposes a built-in feasible flow (s = 0, t = 5) that contains a cycle.
import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

public class Main {
    static final int N = 6, S = 0, T = 5;
    static int[][] f = new int[N][N];

    static int out(int v) {
        int s = 0;
        for (int w = 0; w < N; w++) s += f[v][w];
        return s;
    }

    public static void main(String[] args) {
        int[][] flow = {{0, 1, 5}, {0, 2, 3}, {1, 2, 1}, {1, 3, 4}, {2, 4, 6}, {3, 2, 2}, {3, 5, 6}, {4, 3, 4}, {4, 5, 2}};
        for (int[] e : flow) f[e[0]][e[1]] = e[2];
        System.out.println("Decomposing a flow of value " + out(S) + " on " + flow.length + " edges (s=" + S + ", t=" + T + ")");
        int pieces = 0;
        while (true) {
            int start = S;
            if (out(S) == 0) {
                start = -1;
                for (int v = 0; v < N && start == -1; v++) if (out(v) > 0) start = v;
                if (start == -1) break;
            }
            List<Integer> walk = new ArrayList<>();
            walk.add(start);
            Map<Integer, Integer> pos = new HashMap<>();
            pos.put(start, 0);
            String kind = null;
            while (kind == null) {
                int u = walk.get(walk.size() - 1);
                if (u == T && start == S) { kind = "path"; break; }
                int v = 0;
                while (f[u][v] == 0) v++; // follow any edge that carries flow
                if (pos.containsKey(v)) { // closed a directed cycle
                    walk = new ArrayList<>(walk.subList(pos.get(v), walk.size()));
                    walk.add(v);
                    kind = "cycle";
                } else {
                    pos.put(v, walk.size());
                    walk.add(v);
                }
            }
            int b = Integer.MAX_VALUE;
            for (int i = 0; i + 1 < walk.size(); i++) b = Math.min(b, f[walk.get(i)][walk.get(i + 1)]);
            for (int i = 0; i + 1 < walk.size(); i++) f[walk.get(i)][walk.get(i + 1)] -= b;
            pieces++;
            StringBuilder w = new StringBuilder();
            for (int i = 0; i < walk.size(); i++) w.append(i > 0 ? " -> " : "").append(walk.get(i));
            System.out.printf("  %-5s %s carries %d%n", kind, w, b);
        }
        System.out.println(pieces + " pieces (at most E = " + flow.length + "); each removal zeroes at least one edge");
    }
}

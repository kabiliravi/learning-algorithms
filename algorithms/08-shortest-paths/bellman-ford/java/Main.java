// Bellman-Ford shortest paths with negative edges and negative-cycle detection
// (Erickson, Algorithms, Section 8.7).
// Usage: java Main.java   -- runs on two built-in graphs (source 0).
// Each pass relaxes every tense edge (in input order); after i passes dist(v) is at most the
// length of the shortest walk to v with at most i edges. V-1 passes suffice unless a negative
// cycle is reachable, in which case some edge is still tense afterward.
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.List;

public class Main {
    static final int N = 5;
    static Integer[] dist;

    static String show() {
        List<String> s = new ArrayList<>();
        for (Integer d : dist) s.add(d == null ? "inf" : d.toString());
        return "[" + String.join(", ", s) + "]";
    }

    static boolean tense(int u, int v, int w) {
        return dist[u] != null && (dist[v] == null || dist[u] + w < dist[v]);
    }

    static void bellmanFord(String name, int[][] edges, int s) {
        System.out.println(name + ": V=" + N + ", E=" + edges.length + ", source " + s);
        dist = new Integer[N];
        int[] pred = new int[N], predW = new int[N];
        Arrays.fill(pred, -1);
        dist[s] = 0;
        for (int i = 1; i < N; i++) {
            boolean changed = false;
            for (int[] e : edges)
                if (tense(e[0], e[1], e[2])) { dist[e[1]] = dist[e[0]] + e[2]; pred[e[1]] = e[0]; predW[e[1]] = e[2]; changed = true; }
            System.out.println("  pass " + i + ": " + show());
            if (!changed) { System.out.println("  no tense edges left; stopping early"); break; }
        }
        for (int[] e : edges) { // one more pass: anything still tense?
            if (!tense(e[0], e[1], e[2])) continue;
            pred[e[1]] = e[0];
            predW[e[1]] = e[2];
            int x = e[1];
            for (int k = 0; k < N; k++) x = pred[x]; // walk back V times to land on the cycle
            List<Integer> cycle = new ArrayList<>();
            cycle.add(x);
            int length = predW[x];
            for (int y = pred[x]; y != x; y = pred[y]) { cycle.add(y); length += predW[y]; }
            cycle.add(x);
            Collections.reverse(cycle);
            StringBuilder c = new StringBuilder();
            for (int k = 0; k < cycle.size(); k++) c.append(k > 0 ? " -> " : "").append(cycle.get(k));
            System.out.println("  edge " + e[0] + "->" + e[1] + " still tense: negative cycle " + c + " (length " + length + ")");
            return;
        }
        System.out.println("  shortest distances " + show() + ", predecessors " + Arrays.toString(pred));
    }

    public static void main(String[] args) {
        int[][] good = {{0, 1, 6}, {0, 2, 7}, {1, 2, 8}, {1, 3, 5}, {1, 4, -4}, {2, 3, -3}, {2, 4, 9}, {3, 1, -2}, {4, 0, 2}, {4, 3, 7}};
        int[][] bad = {{0, 1, 6}, {0, 2, 7}, {1, 2, 8}, {1, 3, 5}, {1, 4, -4}, {2, 3, -3}, {2, 4, 9}, {3, 1, -2}, {4, 0, 2}, {4, 3, 1}};
        bellmanFord("graph A", good, 0);
        bellmanFord("graph B", bad, 0);
    }
}

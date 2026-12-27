// Jarnik's (Prim's) minimum spanning tree algorithm (Erickson, Algorithms, Section 7.4).
// Usage: java Main.java [S]   -- start vertex S (default 0).
// Grows one tree from S, always adding the lightest edge with exactly one endpoint in the tree.
// The priority queue is a linear scan over vertices; ties are broken by edge index.
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class Main {
    static final int N = 7;
    static final int[][] EDGES = {{0, 1, 4}, {0, 2, 1}, {1, 2, 2}, {1, 3, 5}, {2, 3, 8}, {2, 4, 10}, {3, 4, 2}, {3, 5, 6}, {4, 5, 3}, {5, 6, 1}};

    static boolean less(int i, int j) {
        return EDGES[i][2] < EDGES[j][2] || (EDGES[i][2] == EDGES[j][2] && i < j);
    }

    public static void main(String[] args) {
        int s = args.length > 0 ? Integer.parseInt(args[0]) : 0;
        List<List<int[]>> adj = new ArrayList<>();
        for (int v = 0; v < N; v++) adj.add(new ArrayList<>());
        for (int i = 0; i < EDGES.length; i++) {
            adj.get(EDGES[i][0]).add(new int[] {EDGES[i][1], i});
            adj.get(EDGES[i][1]).add(new int[] {EDGES[i][0], i});
        }
        boolean[] inTree = new boolean[N];
        int[] best = new int[N]; // best[v]: lightest edge tree->v
        Arrays.fill(best, -1);
        inTree[s] = true;
        for (int[] p : adj.get(s)) best[p[0]] = p[1];
        System.out.println("Jarnik/Prim from vertex " + s);
        int total = 0;
        for (int step = 0; step < N - 1; step++) {
            int v = -1;
            for (int x = 0; x < N; x++) if (!inTree[x] && best[x] != -1 && (v == -1 || less(best[x], best[v]))) v = x; // extract-min
            if (v == -1) break; // graph is disconnected
            int[] e = EDGES[best[v]];
            inTree[v] = true;
            total += e[2];
            System.out.println("  add (" + e[0] + "," + e[1] + ") w=" + e[2] + " -> vertex " + v + " joins the tree");
            for (int[] p : adj.get(v)) if (!inTree[p[0]] && (best[p[0]] == -1 || less(p[1], best[p[0]]))) best[p[0]] = p[1]; // decrease-key
        }
        System.out.println("MST total weight " + total);
    }
}

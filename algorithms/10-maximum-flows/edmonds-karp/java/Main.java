// Edmonds-Karp maximum flow: always augment along a shortest (fewest-edges) residual path,
// found by breadth-first search (Erickson, Algorithms, Section 10.6).
// Usage: java Main.java   -- runs on a built-in flow network, s = 0, t = 5.
// At most O(VE) augmentations, so O(VE^2) time overall, independent of the capacities.
import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.List;

public class Main {
    static final int N = 6, S = 0, T = 5;
    static final int[][] EDGES = {{0, 1, 16}, {0, 2, 13}, {1, 2, 10}, {2, 1, 4}, {1, 3, 12}, {3, 2, 9}, {2, 4, 14}, {4, 3, 7}, {3, 5, 20}, {4, 5, 4}};
    static int[][] res = new int[N][N];

    static List<Integer> bfsPath() {
        int[] parent = new int[N];
        Arrays.fill(parent, -1);
        parent[S] = S;
        ArrayDeque<Integer> queue = new ArrayDeque<>();
        queue.add(S);
        while (!queue.isEmpty()) {
            int u = queue.poll();
            for (int v = 0; v < N; v++) if (res[u][v] > 0 && parent[v] == -1) { parent[v] = u; queue.add(v); }
        }
        if (parent[T] == -1) return null;
        List<Integer> path = new ArrayList<>();
        for (int x = T; x != S; x = parent[x]) path.add(x);
        path.add(S);
        Collections.reverse(path);
        return path;
    }

    public static void main(String[] args) {
        for (int[] e : EDGES) res[e[0]][e[1]] += e[2];
        System.out.println("Edmonds-Karp on V=" + N + ", E=" + EDGES.length + ", s=" + S + ", t=" + T);
        int total = 0, rounds = 0;
        List<Integer> path;
        while ((path = bfsPath()) != null) {
            int b = Integer.MAX_VALUE;
            for (int i = 0; i + 1 < path.size(); i++) b = Math.min(b, res[path.get(i)][path.get(i + 1)]);
            for (int i = 0; i + 1 < path.size(); i++) { res[path.get(i)][path.get(i + 1)] -= b; res[path.get(i + 1)][path.get(i)] += b; }
            total += b;
            rounds++;
            StringBuilder p = new StringBuilder();
            for (int i = 0; i < path.size(); i++) p.append(i > 0 ? " -> " : "").append(path.get(i));
            System.out.println("  augmentation " + rounds + ": " + p + " (" + (path.size() - 1) + " edges) by " + b);
        }
        System.out.println("maximum flow value " + total + " after " + rounds + " augmentations");
        List<String> fl = new ArrayList<>();
        for (int[] e : EDGES) fl.add(e[0] + "->" + e[1] + ":" + Math.min(Math.max(0, e[2] - res[e[0]][e[1]]), e[2]) + "/" + e[2]);
        System.out.println("edge flows: " + String.join(", ", fl));
    }
}

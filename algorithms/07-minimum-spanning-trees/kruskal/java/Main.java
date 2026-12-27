// Kruskal's minimum spanning tree algorithm with union-find (Erickson, Algorithms, Section 7.5).
// Usage: java Main.java   -- runs on a built-in weighted undirected graph.
// Ties between equal weights are broken by edge index, which makes all weights distinct.
import java.util.Arrays;
import java.util.Comparator;

public class Main {
    static final int N = 7;
    static final int[][] EDGES = {{0, 1, 4}, {0, 2, 1}, {1, 2, 2}, {1, 3, 5}, {2, 3, 8}, {2, 4, 10}, {3, 4, 2}, {3, 5, 6}, {4, 5, 3}, {5, 6, 1}};
    static int[] parent = new int[N], rank = new int[N];

    static int find(int x) {
        while (parent[x] != x) { parent[x] = parent[parent[x]]; x = parent[x]; } // path halving
        return x;
    }

    public static void main(String[] args) {
        for (int i = 0; i < N; i++) parent[i] = i;
        Integer[] order = new Integer[EDGES.length];
        for (int i = 0; i < order.length; i++) order[i] = i;
        Arrays.sort(order, Comparator.<Integer>comparingInt(i -> EDGES[i][2]).thenComparingInt(i -> i));
        System.out.println("Kruskal on V=" + N + ", E=" + EDGES.length + "; edges in sorted order:");
        int total = 0, count = 0;
        for (int i : order) {
            int u = EDGES[i][0], v = EDGES[i][1], w = EDGES[i][2];
            int ru = find(u), rv = find(v);
            if (ru == rv) { System.out.printf("  (%d,%d) w=%2d: useless (both ends in one component)%n", u, v, w); continue; }
            if (rank[ru] < rank[rv]) { int t = ru; ru = rv; rv = t; } // union by rank
            parent[rv] = ru;
            if (rank[ru] == rank[rv]) rank[ru]++;
            count++;
            total += w;
            System.out.printf("  (%d,%d) w=%2d: safe -> add%n", u, v, w);
        }
        System.out.println("MST has " + count + " edges, total weight " + total);
    }
}

// Graph representations: adjacency lists vs adjacency matrix (Erickson, Algorithms, Sections 5.3-5.4).
// Usage: java Main.java   -- builds both structures for a sample undirected graph.
import java.util.ArrayList;
import java.util.Collections;
import java.util.List;
import java.util.stream.Collectors;

public class Main {
    public static void main(String[] args) {
        int n = 8;
        int[][] edges = {{0, 1}, {0, 2}, {1, 2}, {1, 3}, {2, 4}, {3, 4}, {3, 5}, {6, 7}};
        List<List<Integer>> adj = new ArrayList<>(); // adjacency lists: O(V + E) space
        for (int v = 0; v < n; v++) adj.add(new ArrayList<>());
        int[][] mat = new int[n][n];                 // adjacency matrix: O(V^2) space
        for (int[] e : edges) {
            adj.get(e[0]).add(e[1]);
            adj.get(e[1]).add(e[0]);
            mat[e[0]][e[1]] = mat[e[1]][e[0]] = 1;
        }
        for (List<Integer> l : adj) Collections.sort(l);
        System.out.println("Undirected graph with V=" + n + ", E=" + edges.length);
        System.out.println("adjacency lists:");
        for (int v = 0; v < n; v++)
            System.out.println("  " + v + ": " + adj.get(v).stream().map(String::valueOf).collect(Collectors.joining(" ")));
        System.out.println("adjacency matrix:");
        StringBuilder degs = new StringBuilder("degrees:");
        int total = 0;
        for (int v = 0; v < n; v++) {
            StringBuilder row = new StringBuilder("  ");
            for (int w = 0; w < n; w++) row.append(w > 0 ? " " : "").append(mat[v][w]);
            System.out.println(row);
            degs.append(" ").append(v).append(":").append(adj.get(v).size());
            total += adj.get(v).size();
        }
        System.out.println(degs);
        System.out.println("sum of degrees = " + total + " = 2E");
        for (int[] q : new int[][] {{3, 4}, {0, 5}}) {
            int u = q[0], v = q[1];
            boolean inList = adj.get(u).contains(v), inMat = mat[u][v] == 1;
            System.out.println("edge " + u + "-" + v + "? list: " + (inList ? "yes" : "no") + " (scanned " + adj.get(u).size()
                + " entries), matrix: " + (inMat ? "yes" : "no") + " (1 lookup)");
        }
        System.out.println("storage: lists " + (n + 2 * edges.length) + " cells, matrix " + n * n + " cells");
    }
}

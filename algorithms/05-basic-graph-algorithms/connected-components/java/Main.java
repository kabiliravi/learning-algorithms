// Counting and labeling connected components with whatever-first search over all vertices
// (Erickson, Algorithms, Section 5.6 "Disconnected Graphs").
// Usage: java Main.java   -- runs on a built-in graph with three components.
import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Deque;
import java.util.List;

public class Main {
    public static void main(String[] args) {
        int n = 11;
        int[][] edges = {{0, 1}, {0, 2}, {1, 3}, {2, 3}, {3, 4}, {4, 5}, {5, 6}, {4, 6}, {7, 8}, {8, 9}};
        List<List<Integer>> adj = new ArrayList<>();
        for (int v = 0; v < n; v++) adj.add(new ArrayList<>());
        for (int[] e : edges) { adj.get(e[0]).add(e[1]); adj.get(e[1]).add(e[0]); }
        int[] comp = new int[n];
        Arrays.fill(comp, -1);
        int count = 0;
        for (int v = 0; v < n; v++) { // WFSALL: start a new search at each unmarked vertex
            if (comp[v] != -1) continue;
            Deque<Integer> stack = new ArrayDeque<>();
            stack.push(v);
            while (!stack.isEmpty()) {
                int u = stack.pop();
                if (comp[u] == -1) {
                    comp[u] = count;
                    for (int w : adj.get(u)) if (comp[w] == -1) stack.push(w);
                }
            }
            count++;
        }
        System.out.println("Connected components of a graph with V=" + n + ", E=" + edges.length);
        System.out.println("number of components: " + count);
        System.out.println("component label of each vertex: " + Arrays.toString(comp));
        for (int c = 0; c < count; c++) {
            List<Integer> members = new ArrayList<>();
            for (int v = 0; v < n; v++) if (comp[v] == c) members.add(v);
            System.out.println("  component " + c + ": " + members);
        }
        for (int[] q : new int[][] {{0, 6}, {2, 8}, {10, 10}})
            System.out.println("connected(" + q[0] + ", " + q[1] + ")? " + (comp[q[0]] == comp[q[1]] ? "yes" : "no"));
    }
}

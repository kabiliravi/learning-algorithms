// Detecting directed cycles with depth-first search (Erickson, Algorithms, Section 6.2).
// Usage: java Main.java   -- checks a cyclic graph and a DAG; prints a cycle if one exists.
import java.util.ArrayList;
import java.util.Collections;
import java.util.List;
import java.util.stream.Collectors;

public class Main {
    static final int NEW = 0, ACTIVE = 1, FINISHED = 2;
    static List<List<Integer>> adj;
    static int[] status, parent;

    static List<Integer> dfs(int v) {
        status[v] = ACTIVE;
        for (int w : adj.get(v)) {
            if (status[w] == ACTIVE) { // back edge v->w closes a cycle
                List<Integer> cycle = new ArrayList<>();
                cycle.add(v);
                for (int x = v; x != w;) { x = parent[x]; cycle.add(x); }
                Collections.reverse(cycle);
                cycle.add(w);
                return cycle;
            }
            if (status[w] == NEW) {
                parent[w] = v;
                List<Integer> found = dfs(w);
                if (found != null) return found;
            }
        }
        status[v] = FINISHED;
        return null;
    }

    static List<Integer> findCycle(int n, int[][] edges) {
        adj = new ArrayList<>();
        for (int v = 0; v < n; v++) adj.add(new ArrayList<>());
        for (int[] e : edges) adj.get(e[0]).add(e[1]);
        status = new int[n];
        parent = new int[n];
        for (int v = 0; v < n; v++) {
            if (status[v] == NEW) {
                List<Integer> found = dfs(v);
                if (found != null) return found;
            }
        }
        return null;
    }

    public static void main(String[] args) {
        String[] names = {"cyclic", "dag", "self-loop"};
        int[] sizes = {8, 8, 2};
        int[][][] graphs = {
            {{0, 1}, {0, 2}, {0, 4}, {0, 5}, {1, 3}, {2, 3}, {2, 6}, {3, 4}, {4, 1}, {5, 6}, {6, 7}, {7, 5}},
            {{0, 1}, {0, 2}, {1, 3}, {2, 3}, {3, 4}, {2, 5}, {5, 4}, {6, 5}, {6, 7}, {7, 4}},
            {{0, 1}, {1, 1}}};
        System.out.println("Directed cycle detection");
        for (int g = 0; g < graphs.length; g++) {
            List<Integer> cycle = findCycle(sizes[g], graphs[g]);
            if (cycle == null) System.out.println(names[g] + ": acyclic (a DAG)");
            else System.out.println(names[g] + ": cycle " + cycle.stream().map(String::valueOf).collect(Collectors.joining(" -> ")));
        }
    }
}

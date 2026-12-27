// Strong components in linear time: Kosaraju and Sharir's two-pass algorithm
// (Erickson, Algorithms, Sections 6.5-6.6).
// Usage: java Main.java   -- runs on a built-in directed graph.
import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.Deque;
import java.util.List;
import java.util.TreeSet;

public class Main {
    static final int N = 8;
    static final int[][] EDGES = {{0, 1}, {1, 2}, {2, 0}, {2, 3}, {3, 4}, {4, 5}, {5, 3}, {6, 5}, {6, 7}, {7, 6}};
    static List<List<Integer>> adj = new ArrayList<>(), radj = new ArrayList<>();
    static boolean[] seen = new boolean[N];
    static Deque<Integer> stack = new ArrayDeque<>();
    static int[] root = new int[N];

    static void dfsRev(int v) { // pass 1: DFS of rev(G), pushing vertices in postorder
        seen[v] = true;
        for (int w : radj.get(v)) if (!seen[w]) dfsRev(w);
        stack.push(v);
    }

    static void label(int v, int r, List<Integer> comp) {
        root[v] = r;
        comp.add(v);
        for (int w : adj.get(v)) if (root[w] == -1) label(w, r, comp);
    }

    public static void main(String[] args) {
        for (int v = 0; v < N; v++) { adj.add(new ArrayList<>()); radj.add(new ArrayList<>()); }
        for (int[] e : EDGES) { adj.get(e[0]).add(e[1]); radj.get(e[1]).add(e[0]); }
        for (int v = 0; v < N; v++) if (!seen[v]) dfsRev(v);
        Arrays.fill(root, -1);
        List<List<Integer>> comps = new ArrayList<>();
        while (!stack.isEmpty()) { // pass 2: each search in G peels off one sink component
            int v = stack.pop();
            if (root[v] == -1) {
                List<Integer> comp = new ArrayList<>();
                label(v, v, comp);
                Collections.sort(comp);
                comps.add(comp);
            }
        }
        int[] cid = new int[N];
        for (int i = 0; i < comps.size(); i++) for (int v : comps.get(i)) cid[v] = i;
        System.out.println("Strong components (Kosaraju-Sharir)");
        System.out.println(comps.size() + " components, found sink-first:");
        for (int i = 0; i < comps.size(); i++) System.out.println("  C" + i + ": " + comps.get(i));
        System.out.println("root label of each vertex: " + Arrays.toString(root));
        TreeSet<Integer> dag = new TreeSet<>();
        for (int[] e : EDGES) if (cid[e[0]] != cid[e[1]]) dag.add(cid[e[0]] * 1000 + cid[e[1]]);
        List<String> parts = new ArrayList<>();
        for (int k : dag) parts.add("C" + k / 1000 + "->C" + k % 1000);
        System.out.println("condensation DAG edges: " + String.join(", ", parts));
    }
}

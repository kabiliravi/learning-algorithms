// Strong components in one depth-first search: Tarjan's algorithm with low values
// (Erickson, Algorithms, Section 6.6).
// Usage: java Main.java   -- runs on a built-in directed graph.
import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.Deque;
import java.util.List;

public class Main {
    static final int N = 8;
    static final int[][] EDGES = {{0, 1}, {1, 2}, {2, 0}, {2, 3}, {3, 4}, {4, 5}, {5, 3}, {6, 5}, {6, 7}, {7, 6}};
    static List<List<Integer>> adj = new ArrayList<>();
    static int[] pre = new int[N], low = new int[N];
    static boolean[] onStack = new boolean[N];
    static Deque<Integer> stack = new ArrayDeque<>();
    static List<List<Integer>> comps = new ArrayList<>();
    static int clock = 0;

    static void dfs(int v) {
        pre[v] = low[v] = ++clock;
        stack.push(v);
        onStack[v] = true;
        for (int w : adj.get(v)) {
            if (pre[w] == 0) { dfs(w); low[v] = Math.min(low[v], low[w]); }
            else if (onStack[w]) low[v] = Math.min(low[v], pre[w]); // w's component is not finished yet
        }
        if (low[v] == pre[v]) { // v is the root of a strong component
            List<Integer> comp = new ArrayList<>();
            int w;
            do { w = stack.pop(); onStack[w] = false; comp.add(w); } while (w != v);
            Collections.sort(comp);
            comps.add(comp);
        }
    }

    public static void main(String[] args) {
        for (int v = 0; v < N; v++) adj.add(new ArrayList<>());
        for (int[] e : EDGES) adj.get(e[0]).add(e[1]);
        for (int v = 0; v < N; v++) if (pre[v] == 0) dfs(v);
        System.out.println("Strong components (Tarjan)");
        System.out.println("pre " + Arrays.toString(pre));
        System.out.println("low " + Arrays.toString(low));
        System.out.println(comps.size() + " components, found sink-first:");
        for (int i = 0; i < comps.size(); i++) System.out.println("  C" + i + ": " + comps.get(i));
    }
}

// Depth-first search: preorder, postorder, clock times and edge classification
// (Erickson, Algorithms, Section 6.1).
// Usage: java Main.java   -- runs DFSALL on a built-in directed graph.
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class Main {
    static final int N = 8;
    static final int[][] EDGES = {{0, 1}, {0, 2}, {0, 4}, {0, 5}, {1, 3}, {2, 3}, {2, 6}, {3, 4}, {4, 1}, {5, 6}, {6, 7}, {7, 5}};
    static List<List<Integer>> adj = new ArrayList<>();
    static int[] pre = new int[N], post = new int[N], parent = new int[N];
    static List<Integer> preorder = new ArrayList<>(), postorder = new ArrayList<>();
    static int clock = 0;

    static void dfs(int v) {
        pre[v] = ++clock; // v becomes active
        preorder.add(v);
        for (int w : adj.get(v)) if (pre[w] == 0) { parent[w] = v; dfs(w); }
        post[v] = ++clock; // v is finished
        postorder.add(v);
    }

    public static void main(String[] args) {
        for (int v = 0; v < N; v++) adj.add(new ArrayList<>());
        for (int[] e : EDGES) adj.get(e[0]).add(e[1]);
        Arrays.fill(parent, -1);
        for (int v = 0; v < N; v++) if (pre[v] == 0) dfs(v); // DFSALL
        System.out.println("DFS of a directed graph with V=" + N + ", E=" + EDGES.length);
        for (int v = 0; v < N; v++) System.out.printf("  vertex %d: [pre %2d, post %2d] parent %d%n", v, pre[v], post[v], parent[v]);
        System.out.println("preorder  " + preorder);
        System.out.println("postorder " + postorder);
        for (int[] e : EDGES) { // compare the active intervals [pre, post]
            int u = e[0], v = e[1];
            String kind;
            if (parent[v] == u) kind = "tree";
            else if (pre[u] < pre[v] && post[v] < post[u]) kind = "forward";
            else if (pre[v] <= pre[u] && post[u] <= post[v]) kind = "back";
            else kind = "cross";
            System.out.println("  edge " + u + "->" + v + ": " + kind);
        }
    }
}

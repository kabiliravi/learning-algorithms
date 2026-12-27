// Dynamic programming in DAGs: longest path to a target and number of paths,
// evaluated in DFS postorder (Erickson, Algorithms, Section 6.4).
// Usage: java Main.java [S T]   -- source and target vertices (default 0 and 4).
import java.util.ArrayList;
import java.util.List;

public class Main {
    static final int N = 9;
    static final int[][] EDGES = {{0, 1, 3}, {0, 2, 2}, {1, 3, 4}, {2, 3, 1}, {3, 4, 2}, {2, 5, 7}, {5, 4, 1}, {6, 5, 2}, {6, 7, 3}, {7, 4, 5}, {4, 8, 1}};
    static List<List<int[]>> adj = new ArrayList<>();
    static Integer[] llp = new Integer[N]; // LLP(v): longest path v ~> t; null = no path
    static int[] next = new int[N];
    static long[] paths = new long[N];
    static boolean[] done = new boolean[N];
    static int t;

    static void dfs(int v) { // memoized recursion = DP in postorder
        done[v] = true;
        next[v] = -1;
        if (v == t) { llp[v] = 0; paths[v] = 1; return; }
        for (int[] e : adj.get(v)) {
            int w = e[0], wt = e[1];
            if (!done[w]) dfs(w);
            paths[v] += paths[w];
            if (llp[w] != null && (llp[v] == null || wt + llp[w] > llp[v])) { llp[v] = wt + llp[w]; next[v] = w; }
        }
    }

    public static void main(String[] args) {
        int s = 0;
        t = 4;
        if (args.length == 2) { s = Integer.parseInt(args[0]); t = Integer.parseInt(args[1]); }
        for (int v = 0; v < N; v++) adj.add(new ArrayList<>());
        for (int[] e : EDGES) adj.get(e[0]).add(new int[] {e[1], e[2]});
        for (int v = 0; v < N; v++) if (!done[v]) dfs(v);
        System.out.println("Longest paths to t=" + t + " in a weighted DAG with V=" + N + ", E=" + EDGES.length);
        for (int v = 0; v < N; v++) System.out.printf("  LLP(%d) = %4s, paths to t = %d%n", v, llp[v] == null ? "-inf" : llp[v].toString(), paths[v]);
        if (llp[s] == null) { System.out.println("no path from " + s + " to " + t); return; }
        StringBuilder path = new StringBuilder().append(s);
        for (int v = s; v != t;) { v = next[v]; path.append(" -> ").append(v); }
        System.out.println("longest path " + s + " ~> " + t + ": " + path + " (length " + llp[s] + ")");
    }
}

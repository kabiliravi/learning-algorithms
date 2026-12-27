// Whatever-first search with three kinds of bag: stack (depth-first-ish), queue
// (breadth-first) and priority queue (best-first) (Erickson, Algorithms, Sections 5.5-5.6).
// Usage: java Main.java [S]   -- start vertex (default 0).
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class Main {
    static final int N = 7;
    static final int[][] EDGES = {{0, 1, 4}, {0, 2, 1}, {1, 2, 2}, {1, 3, 5}, {2, 3, 8}, {2, 4, 10}, {3, 4, 2}, {3, 5, 6}, {4, 5, 3}, {5, 6, 1}};
    static List<List<int[]>> adj = new ArrayList<>();
    static int[] parent, depth;
    static List<Integer> order;
    static int inserts, treeWeight;

    /** Put {parent, vertex, weight} triples into the bag; mark a vertex when it is taken out. */
    static void wfs(int s, String kind) {
        List<int[]> bag = new ArrayList<>();
        bag.add(new int[] {-1, s, 0});
        boolean[] marked = new boolean[N];
        parent = new int[N];
        depth = new int[N];
        Arrays.fill(parent, -1);
        order = new ArrayList<>();
        inserts = 1;
        treeWeight = 0;
        while (!bag.isEmpty()) {
            int k;
            if (kind.equals("stack")) k = bag.size() - 1;
            else if (kind.equals("queue")) k = 0;
            else {
                k = 0;
                for (int i = 1; i < bag.size(); i++) {
                    int[] a = bag.get(i), b = bag.get(k);
                    if (a[2] < b[2] || (a[2] == b[2] && (a[1] < b[1] || (a[1] == b[1] && a[0] < b[0])))) k = i;
                }
            }
            int[] it = bag.remove(k);
            int p = it[0], v = it[1];
            if (!marked[v]) {
                marked[v] = true;
                parent[v] = p;
                depth[v] = p >= 0 ? depth[p] + 1 : 0;
                treeWeight += it[2];
                order.add(v);
                for (int[] e : adj.get(v)) { bag.add(new int[] {v, e[0], e[1]}); inserts++; }
            }
        }
    }

    public static void main(String[] args) {
        int s = args.length > 0 ? Integer.parseInt(args[0]) : 0;
        for (int v = 0; v < N; v++) adj.add(new ArrayList<>());
        for (int[] e : EDGES) { adj.get(e[0]).add(new int[] {e[1], e[2]}); adj.get(e[1]).add(new int[] {e[0], e[2]}); }
        for (List<int[]> l : adj) l.sort((a, b) -> Integer.compare(a[0], b[0]));
        System.out.println("Whatever-first search from " + s + " (V=" + N + ", E=" + EDGES.length + ")");
        for (String kind : new String[] {"stack", "queue", "priority"}) {
            wfs(s, kind);
            System.out.printf("%8s bag: visit order %s%n", kind, order);
            System.out.println("          parents " + Arrays.toString(parent) + ", " + inserts + " bag insertions");
            if (kind.equals("queue")) System.out.println("          depths (fewest edges from " + s + ") " + Arrays.toString(depth));
            if (kind.equals("priority")) System.out.println("          tree weight " + treeWeight + " (best-first by edge weight is Jarnik/Prim)");
        }
    }
}

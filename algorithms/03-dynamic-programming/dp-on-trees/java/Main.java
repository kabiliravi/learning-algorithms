// Dynamic programming on trees: maximum independent set in a rooted tree
// (Erickson, Algorithms, Section 3.10).
// Usage: java Main.java P0 P1 ... -- parent of each vertex (-1 for the root; parent[v] < v).
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class Main {
    static int treeMis(int[] parent, List<Integer> chosen) {
        int n = parent.length;
        List<List<Integer>> children = new ArrayList<>();
        for (int v = 0; v < n; v++) children.add(new ArrayList<>());
        for (int v = 1; v < n; v++) children.get(parent[v]).add(v);
        int[] yes = new int[n], no = new int[n]; // best set in subtree(v) with / without v
        for (int v = n - 1; v >= 0; v--) { // children before parents
            yes[v] = 1;
            for (int w : children.get(v)) { yes[v] += no[w]; no[v] += Math.max(yes[w], no[w]); }
        }
        boolean[] taken = new boolean[n];
        for (int v = 0; v < n; v++) { // reconstruct top-down
            boolean parentTaken = v > 0 && taken[parent[v]];
            taken[v] = !parentTaken && yes[v] >= no[v];
            if (taken[v]) chosen.add(v);
        }
        return Math.max(yes[0], no[0]);
    }

    public static void main(String[] args) {
        System.out.println("Maximum independent set in a tree");
        int[][] trees = args.length > 0 ? new int[][] {Arrays.stream(args).mapToInt(Integer::parseInt).toArray()} : new int[][] {
            {-1, 0, 0, 1, 1, 2, 2, 3, 3, 6},
            {-1, 0, 1, 2, 3, 4, 5},
            {-1, 0, 0, 0, 0, 0},
            {-1},
            {-1, 0, 0, 0, 1, 1, 2, 3, 3, 3, 4, 7, 7, 9}};
        for (int[] parent : trees) {
            List<Integer> chosen = new ArrayList<>();
            int size = treeMis(parent, chosen);
            System.out.println("parents " + Arrays.toString(parent) + ": MIS size " + size + ", vertices " + chosen);
        }
    }
}

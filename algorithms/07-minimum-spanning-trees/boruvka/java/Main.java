// Boruvka's minimum spanning tree algorithm (Erickson, Algorithms, Section 7.3).
// Usage: java Main.java   -- runs on a built-in weighted undirected graph.
// Each round, every component adds its lightest outgoing (safe) edge; the number of
// components at least halves, so there are at most ceil(log2 V) rounds. Ties: edge index.
import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Deque;
import java.util.List;

public class Main {
    static final int N = 7;
    static final int[][] EDGES = {{0, 1, 4}, {0, 2, 1}, {1, 2, 2}, {1, 3, 5}, {2, 3, 8}, {2, 4, 10}, {3, 4, 2}, {3, 5, 6}, {4, 5, 3}, {5, 6, 1}};

    static boolean less(int i, int j) {
        return EDGES[i][2] < EDGES[j][2] || (EDGES[i][2] == EDGES[j][2] && i < j);
    }

    static int labelComponents(List<List<Integer>> treeAdj, int[] comp) { // COUNTANDLABEL over F
        Arrays.fill(comp, -1);
        int count = 0;
        for (int s = 0; s < N; s++) {
            if (comp[s] != -1) continue;
            Deque<Integer> stack = new ArrayDeque<>();
            stack.push(s);
            comp[s] = count;
            while (!stack.isEmpty()) {
                int v = stack.pop();
                for (int w : treeAdj.get(v)) if (comp[w] == -1) { comp[w] = count; stack.push(w); }
            }
            count++;
        }
        return count;
    }

    public static void main(String[] args) {
        List<List<Integer>> treeAdj = new ArrayList<>();
        for (int v = 0; v < N; v++) treeAdj.add(new ArrayList<>());
        boolean[] inF = new boolean[EDGES.length];
        int[] comp = new int[N];
        int total = 0, rounds = 0;
        System.out.println("Boruvka on V=" + N + ", E=" + EDGES.length);
        while (true) {
            int count = labelComponents(treeAdj, comp);
            if (count == 1) break;
            rounds++;
            int[] safe = new int[count]; // lightest edge leaving each component
            Arrays.fill(safe, -1);
            for (int i = 0; i < EDGES.length; i++) {
                int cu = comp[EDGES[i][0]], cv = comp[EDGES[i][1]];
                if (cu == cv) continue;
                if (safe[cu] == -1 || less(i, safe[cu])) safe[cu] = i;
                if (safe[cv] == -1 || less(i, safe[cv])) safe[cv] = i;
            }
            List<String> added = new ArrayList<>();
            for (int c = 0; c < count; c++) {
                int i = safe[c];
                if (i != -1 && !inF[i]) {
                    inF[i] = true;
                    int u = EDGES[i][0], v = EDGES[i][1], w = EDGES[i][2];
                    treeAdj.get(u).add(v);
                    treeAdj.get(v).add(u);
                    total += w;
                    added.add("(" + u + "," + v + ") w=" + w);
                }
            }
            System.out.println("  round " + rounds + ": " + count + " components " + Arrays.toString(comp));
            System.out.println("    safe edges added: " + String.join(", ", added));
        }
        System.out.println("MST total weight " + total + " after " + rounds + " rounds");
    }
}

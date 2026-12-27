// Scheduling classes (interval scheduling): greedy by earliest finish time
// (Erickson, Algorithms, Section 4.2).
// Usage: java Main.java S1 F1 S2 F2 ...   -- start and finish times of each class (closed intervals).
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class Main {
    /** Repeatedly take the compatible class that finishes first. */
    static List<Integer> greedySchedule(int[][] c) {
        Integer[] order = new Integer[c.length];
        for (int i = 0; i < c.length; i++) order[i] = i;
        Arrays.sort(order, (i, j) -> Integer.compare(c[i][1], c[j][1])); // stable sort by finish time
        List<Integer> chosen = new ArrayList<>();
        for (int i : order) if (chosen.isEmpty() || c[i][0] > c[chosen.get(chosen.size() - 1)][1]) chosen.add(i);
        return chosen;
    }

    /** Largest set of pairwise disjoint classes, checking all 2^n subsets. */
    static int bruteForce(int[][] c) {
        int n = c.length, best = 0;
        for (int mask = 0; mask < 1 << n; mask++) {
            List<int[]> chosen = new ArrayList<>();
            for (int i = 0; i < n; i++) if ((mask >> i & 1) == 1) chosen.add(c[i]);
            chosen.sort((a, b) -> Integer.compare(a[0], b[0]));
            boolean ok = true;
            for (int k = 1; k < chosen.size(); k++) if (chosen.get(k)[0] <= chosen.get(k - 1)[1]) ok = false;
            if (ok) best = Math.max(best, chosen.size());
        }
        return best;
    }

    public static void main(String[] args) {
        int[][] classes = {{1, 4}, {3, 5}, {0, 6}, {5, 7}, {3, 9}, {5, 9}, {6, 10}, {8, 11}, {8, 12}, {2, 14}, {12, 16}};
        if (args.length > 1) {
            classes = new int[args.length / 2][];
            for (int i = 0; i < classes.length; i++) classes[i] = new int[] {Integer.parseInt(args[2 * i]), Integer.parseInt(args[2 * i + 1])};
        }
        System.out.println("Class scheduling (earliest finish time first)");
        StringBuilder sb = new StringBuilder("classes:");
        for (int i = 0; i < classes.length; i++) sb.append(" ").append(i).append(":[").append(classes[i][0]).append(",").append(classes[i][1]).append("]");
        System.out.println(sb);
        List<Integer> chosen = greedySchedule(classes);
        sb = new StringBuilder("greedy picks:");
        for (int i : chosen) sb.append(" ").append(i).append(":[").append(classes[i][0]).append(",").append(classes[i][1]).append("]");
        System.out.println(sb);
        System.out.println("greedy count " + chosen.size() + ", brute-force maximum " + bruteForce(classes));
    }
}

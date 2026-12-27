// Storing files on tape: greedy order by length / frequency ratio (Erickson, Algorithms, Section 4.1).
// Usage: java Main.java L1 F1 L2 F2 ...   -- length and access frequency of each file.
import java.util.Arrays;

public class Main {
    /** Sum over files k of F[k] * (length of everything up to and including k). */
    static long cost(Integer[] order, int[] length, int[] freq) {
        long total = 0, pos = 0;
        for (int k : order) { pos += length[k]; total += (long) freq[k] * pos; }
        return total;
    }

    /** Sort by increasing L/F, comparing L[i]*F[j] with L[j]*F[i] (stable sort). */
    static Integer[] greedyOrder(int[] length, int[] freq) {
        Integer[] order = new Integer[length.length];
        for (int i = 0; i < order.length; i++) order[i] = i;
        Arrays.sort(order, (i, j) -> Long.compare((long) length[i] * freq[j], (long) length[j] * freq[i]));
        return order;
    }

    /** Try every permutation to confirm the greedy order is optimal. */
    static long bruteForce(int[] length, int[] freq, Integer[] prefix, int size, boolean[] used) {
        int n = length.length;
        if (size == n) return cost(prefix, length, freq);
        long best = Long.MAX_VALUE;
        for (int k = 0; k < n; k++) {
            if (!used[k]) {
                used[k] = true;
                prefix[size] = k;
                best = Math.min(best, bruteForce(length, freq, prefix, size + 1, used));
                used[k] = false;
            }
        }
        return best;
    }

    public static void main(String[] args) {
        System.out.println("Storing files on tape");
        int[][][] cases = {{{8, 3, 5, 2, 7, 4}, {1, 1, 1, 1, 1, 1}}, {{8, 3, 5, 2, 7, 4}, {9, 1, 4, 1, 6, 2}}};
        if (args.length > 1) {
            int n = args.length / 2;
            int[] l = new int[n], f = new int[n];
            for (int i = 0; i < n; i++) { l[i] = Integer.parseInt(args[2 * i]); f[i] = Integer.parseInt(args[2 * i + 1]); }
            cases = new int[][][] {{l, f}};
        }
        for (int[][] c : cases) {
            int[] length = c[0], freq = c[1];
            int n = length.length;
            Integer[] identity = new Integer[n];
            for (int i = 0; i < n; i++) identity[i] = i;
            Integer[] order = greedyOrder(length, freq);
            long best = bruteForce(length, freq, new Integer[n], 0, new boolean[n]);
            System.out.println("lengths " + Arrays.toString(length) + " frequencies " + Arrays.toString(freq));
            System.out.println("  given order cost " + cost(identity, length, freq));
            System.out.println("  greedy order " + Arrays.toString(order) + " cost " + cost(order, length, freq) + "; brute-force optimum " + best);
        }
    }
}

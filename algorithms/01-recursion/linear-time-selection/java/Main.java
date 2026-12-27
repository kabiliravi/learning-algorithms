// Linear-time selection: Quickselect with median-of-medians pivots
// (Blum, Floyd, Pratt, Rivest, Tarjan; Erickson, Algorithms, Section 1.8).
// Usage: java Main.java K N1 N2 ...   -- prints the K-th smallest (1-based) of the numbers.
import java.util.Arrays;

public class Main {
    static int calls = 0; // number of MOMSELECT calls

    static int[] sorted(int[] a) { int[] b = a.clone(); Arrays.sort(b); return b; }

    /** Return the k-th smallest element of a (1 <= k <= a.length). */
    static int momSelect(int[] a, int k) {
        calls++;
        int n = a.length;
        if (n <= 25) return sorted(a)[k - 1]; // brute force small inputs
        int[] medians = new int[(n + 4) / 5];
        for (int i = 0, g = 0; i < n; i += 5, g++) {
            int[] block = sorted(Arrays.copyOfRange(a, i, Math.min(n, i + 5)));
            medians[g] = block[block.length / 2]; // median of each block of five
        }
        int mom = momSelect(medians, medians.length / 2); // pivot
        int[] less = Arrays.stream(a).filter(x -> x < mom).toArray();
        int[] greater = Arrays.stream(a).filter(x -> x > mom).toArray();
        int equal = n - less.length - greater.length;
        if (k <= less.length) return momSelect(less, k);
        if (k <= less.length + equal) return mom;
        return momSelect(greater, k - less.length - equal);
    }

    public static void main(String[] args) {
        System.out.println("Median-of-medians selection");
        if (args.length > 1) {
            int k = Integer.parseInt(args[0]);
            int[] a = Arrays.stream(args).skip(1).mapToInt(Integer::parseInt).toArray();
            System.out.println(k + "-th smallest = " + momSelect(a, k));
            return;
        }
        int[] small = {3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5};
        int[] ranks = new int[small.length];
        for (int k = 0; k < small.length; k++) ranks[k] = momSelect(small, k + 1);
        System.out.println(Arrays.toString(small) + " by rank: " + Arrays.toString(ranks));
        int[] a = new int[1000];
        for (int i = 0; i < 1000; i++) a[i] = (i * 7919 + 13) % 10007;
        int[] s = sorted(a);
        for (int k : new int[] {1, 250, 500, 501, 1000}) {
            calls = 0;
            int v = momSelect(a, k);
            System.out.println("n=1000 k=" + k + ": " + v + " (sorted check " + s[k - 1] + ", " + calls + " calls)");
        }
    }
}

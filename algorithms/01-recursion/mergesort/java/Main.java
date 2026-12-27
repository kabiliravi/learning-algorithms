// Mergesort (Erickson, Algorithms, Section 1.4).
// Usage: java Main.java [N1 N2 ...]   -- sorts the given integers (default: built-in samples).
import java.util.Arrays;

public class Main {
    /** Merge the sorted runs a[lo..mid) and a[mid..hi). */
    static void merge(int[] a, int lo, int mid, int hi) {
        int[] b = new int[hi - lo];
        int i = lo, j = mid;
        for (int k = 0; k < b.length; k++) {
            if (j >= hi) b[k] = a[i++];
            else if (i >= mid) b[k] = a[j++];
            else if (a[i] <= a[j]) b[k] = a[i++]; // <= keeps the sort stable
            else b[k] = a[j++];
        }
        System.arraycopy(b, 0, a, lo, b.length);
    }

    static void mergeSort(int[] a, int lo, int hi) {
        if (hi - lo > 1) {
            int mid = (lo + hi) / 2;
            mergeSort(a, lo, mid); // recursion fairy sorts each half
            mergeSort(a, mid, hi);
            merge(a, lo, mid, hi);
        }
    }

    public static void main(String[] args) {
        int[][] samples = args.length > 0 ? new int[][] {Arrays.stream(args).mapToInt(Integer::parseInt).toArray()}
            : new int[][] {{38, 27, 43, 3, 9, 82, 10}, {5, 4, 3, 2, 1}, {}, {42}, {3, -1, 3, 0, -1, 2}};
        System.out.println("Mergesort");
        for (int[] s : samples) {
            int[] a = s.clone();
            mergeSort(a, 0, a.length);
            System.out.println(Arrays.toString(s) + " -> " + Arrays.toString(a));
        }
    }
}

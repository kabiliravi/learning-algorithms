// Quicksort with Lomuto-style partition (Erickson, Algorithms, Section 1.5).
// Usage: java Main.java [N1 N2 ...]   -- sorts the given integers (default: built-in samples).
import java.util.Arrays;

public class Main {
    static void swap(int[] a, int i, int j) { int t = a[i]; a[i] = a[j]; a[j] = t; }

    /** Partition a[lo..hi] around pivot a[p]; return the pivot's final index. */
    static int partition(int[] a, int lo, int hi, int p) {
        swap(a, p, hi); // move the pivot to the end
        int pivot = a[hi], small = lo - 1; // a[lo..small] < pivot
        for (int i = lo; i < hi; i++) if (a[i] < pivot) swap(a, ++small, i);
        swap(a, small + 1, hi);
        return small + 1;
    }

    static void quickSort(int[] a, int lo, int hi) {
        if (lo < hi) {
            int p = lo + (hi - lo) / 2; // middle element as pivot
            int r = partition(a, lo, hi, p);
            quickSort(a, lo, r - 1);
            quickSort(a, r + 1, hi);
        }
    }

    public static void main(String[] args) {
        int[][] samples = args.length > 0 ? new int[][] {Arrays.stream(args).mapToInt(Integer::parseInt).toArray()}
            : new int[][] {{38, 27, 43, 3, 9, 82, 10}, {5, 4, 3, 2, 1}, {}, {42}, {3, -1, 3, 0, -1, 2}};
        System.out.println("Quicksort");
        for (int[] s : samples) {
            int[] a = s.clone();
            quickSort(a, 0, a.length - 1);
            System.out.println(Arrays.toString(s) + " -> " + Arrays.toString(a));
        }
        int[] a = {38, 27, 43, 3, 9, 82, 10};
        int r = partition(a, 0, a.length - 1, 0);
        System.out.println("partition around 38 -> " + Arrays.toString(a) + ", pivot at index " + r);
    }
}

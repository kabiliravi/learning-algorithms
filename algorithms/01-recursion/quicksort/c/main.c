/* Quicksort with Lomuto-style partition (Erickson, Algorithms, Section 1.5).
 * Usage: gcc -O2 -o main main.c && ./main [N1 N2 ...]  -- sorts the given integers. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void swap(int *a, int i, int j) { int t = a[i]; a[i] = a[j]; a[j] = t; }

/* Partition a[lo..hi] around pivot a[p]; return the pivot's final index. */
static int partition(int *a, int lo, int hi, int p) {
    swap(a, p, hi); /* move the pivot to the end */
    int pivot = a[hi], small = lo - 1; /* a[lo..small] < pivot */
    for (int i = lo; i < hi; i++)
        if (a[i] < pivot) swap(a, ++small, i);
    swap(a, small + 1, hi);
    return small + 1;
}

static void quick_sort(int *a, int lo, int hi) {
    if (lo < hi) {
        int p = lo + (hi - lo) / 2; /* middle element as pivot */
        int r = partition(a, lo, hi, p);
        quick_sort(a, lo, r - 1);
        quick_sort(a, r + 1, hi);
    }
}

static void print_array(const int *a, int n) {
    printf("[");
    for (int i = 0; i < n; i++) printf(i ? ", %d" : "%d", a[i]);
    printf("]");
}

static void run(const int *s, int n) {
    int *a = malloc((n + 1) * sizeof(int));
    if (n) memcpy(a, s, n * sizeof(int));
    quick_sort(a, 0, n - 1);
    print_array(s, n); printf(" -> "); print_array(a, n); printf("\n");
    free(a);
}

int main(int argc, char **argv) {
    printf("Quicksort\n");
    if (argc > 1) {
        int *a = malloc((argc - 1) * sizeof(int));
        for (int i = 1; i < argc; i++) a[i - 1] = atoi(argv[i]);
        run(a, argc - 1);
        free(a);
    } else {
        int s1[] = {38, 27, 43, 3, 9, 82, 10}, s2[] = {5, 4, 3, 2, 1}, s4[] = {42}, s5[] = {3, -1, 3, 0, -1, 2};
        run(s1, 7); run(s2, 5); run(NULL, 0); run(s4, 1); run(s5, 6);
    }
    int a[] = {38, 27, 43, 3, 9, 82, 10};
    int r = partition(a, 0, 6, 0);
    printf("partition around 38 -> "); print_array(a, 7); printf(", pivot at index %d\n", r);
    return 0;
}

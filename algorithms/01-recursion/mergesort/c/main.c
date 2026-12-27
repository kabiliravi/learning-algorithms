/* Mergesort (Erickson, Algorithms, Section 1.4).
 * Usage: gcc -O2 -o main main.c && ./main [N1 N2 ...]  -- sorts the given integers. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Merge the sorted runs a[lo..mid) and a[mid..hi) using scratch buffer b. */
static void merge(int *a, int *b, int lo, int mid, int hi) {
    int i = lo, j = mid;
    for (int k = lo; k < hi; k++) {
        if (j >= hi) b[k] = a[i++];
        else if (i >= mid) b[k] = a[j++];
        else if (a[i] <= a[j]) b[k] = a[i++]; /* <= keeps the sort stable */
        else b[k] = a[j++];
    }
    memcpy(a + lo, b + lo, (hi - lo) * sizeof(int));
}

static void merge_sort(int *a, int *b, int lo, int hi) {
    if (hi - lo > 1) {
        int mid = (lo + hi) / 2;
        merge_sort(a, b, lo, mid); /* recursion fairy sorts each half */
        merge_sort(a, b, mid, hi);
        merge(a, b, lo, mid, hi);
    }
}

static void print_array(const int *a, int n) {
    printf("[");
    for (int i = 0; i < n; i++) printf(i ? ", %d" : "%d", a[i]);
    printf("]");
}

static void run(const int *s, int n) {
    int *a = malloc((n + 1) * sizeof(int)), *b = malloc((n + 1) * sizeof(int));
    memcpy(a, s, n * sizeof(int));
    merge_sort(a, b, 0, n);
    print_array(s, n);
    printf(" -> ");
    print_array(a, n);
    printf("\n");
    free(a); free(b);
}

int main(int argc, char **argv) {
    printf("Mergesort\n");
    if (argc > 1) {
        int *a = malloc((argc - 1) * sizeof(int));
        for (int i = 1; i < argc; i++) a[i - 1] = atoi(argv[i]);
        run(a, argc - 1);
        free(a);
        return 0;
    }
    int s1[] = {38, 27, 43, 3, 9, 82, 10}, s2[] = {5, 4, 3, 2, 1}, s4[] = {42}, s5[] = {3, -1, 3, 0, -1, 2};
    run(s1, 7); run(s2, 5); run(NULL, 0); run(s4, 1); run(s5, 6);
    return 0;
}

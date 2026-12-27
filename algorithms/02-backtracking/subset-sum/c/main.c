/* Subset Sum by backtracking (Erickson, Algorithms, Section 2.3).
 * Usage: gcc -O2 -o main main.c && ./main T X1 X2 ...  -- is there a subset of the X's summing to T? */
#include <stdio.h>
#include <stdlib.h>

static long calls;
static int chosen[64], nchosen; /* the subset found, in order */

/* Is there a subset of x[i..n-1] summing to t? Elements are positive. */
static int subset_sum(const int *x, int n, int i, int t) {
    calls++;
    if (t == 0) return 1;
    if (t < 0 || i == n) return 0;
    chosen[nchosen++] = x[i]; /* include x[i] ... */
    if (subset_sum(x, n, i + 1, t - x[i])) return 1;
    nchosen--;                /* ... or exclude it */
    return subset_sum(x, n, i + 1, t);
}

static void print_array(const int *a, int n) {
    printf("[");
    for (int i = 0; i < n; i++) printf(i ? ", %d" : "%d", a[i]);
    printf("]");
}

static void run(const int *x, int n, int t) {
    calls = 0; nchosen = 0;
    int ok = subset_sum(x, n, 0, t);
    printf("X="); print_array(x, n); printf(" T=%d: ", t);
    if (ok) print_array(chosen, nchosen); else printf("no subset");
    printf(" (%ld calls)\n", calls);
}

int main(int argc, char **argv) {
    printf("Subset sum (backtracking)\n");
    if (argc > 2) {
        int n = argc - 2, x[64];
        for (int i = 0; i < n && i < 64; i++) x[i] = atoi(argv[i + 2]);
        run(x, n, atoi(argv[1]));
        return 0;
    }
    int x[] = {8, 6, 7, 5, 3, 10, 9}, ts[] = {15, 5, 4, 48, 49};
    for (int c = 0; c < 5; c++) run(x, 7, ts[c]);
    run(x, 0, 0);
    return 0;
}

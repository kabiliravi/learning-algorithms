/* Subset Sum by dynamic programming, O(nT) time (Erickson, Algorithms, Section 3.8).
 * Usage: gcc -O2 -o main main.c && ./main T X1 X2 ... */
#include <stdio.h>
#include <stdlib.h>

/* Fills ss[i][s] (some subset of x[i..] sums to s); stores one subset in out; returns its size or -1. */
static int subset_sum(const int *x, int n, int t, int *out) {
    char *ss = calloc((size_t)(n + 1) * (t + 1), 1);
#define SS(i, s) ss[(size_t)(i) * (t + 1) + (s)]
    SS(n, 0) = 1;
    for (int i = n - 1; i >= 0; i--) /* row i depends only on row i+1 */
        for (int s = 0; s <= t; s++) SS(i, s) = SS(i + 1, s) || (s >= x[i] && SS(i + 1, s - x[i]));
    int k = -1;
    if (SS(0, t)) {
        k = 0;
        for (int i = 0, s = t; i < n; i++) /* reconstruct, preferring to include x[i] */
            if (s >= x[i] && SS(i + 1, s - x[i])) { out[k++] = x[i]; s -= x[i]; }
    }
#undef SS
    free(ss);
    return k;
}

static void print_array(const int *a, int n) {
    printf("[");
    for (int i = 0; i < n; i++) printf(i ? ", %d" : "%d", a[i]);
    printf("]");
}

static void run(const int *x, int n, int t) {
    int out[64];
    int k = subset_sum(x, n, t, out);
    printf("X="); print_array(x, n); printf(" T=%d: ", t);
    if (k < 0) printf("no subset"); else print_array(out, k);
    printf("\n");
}

int main(int argc, char **argv) {
    printf("Subset sum (dynamic programming)\n");
    if (argc > 2) {
        int n = argc - 2, x[64];
        for (int i = 0; i < n && i < 64; i++) x[i] = atoi(argv[i + 2]);
        run(x, n, atoi(argv[1]));
        return 0;
    }
    int x[] = {8, 6, 7, 5, 3, 10, 9}, ts[] = {15, 5, 4, 48, 49};
    for (int c = 0; c < 5; c++) run(x, 7, ts[c]);
    run(x, 0, 0);
    int big[40], out[64];
    for (int i = 0; i < 40; i++) big[i] = (i * 37) % 101 + 1;
    int tt[] = {1000, 2023};
    for (int c = 0; c < 2; c++) {
        int k = subset_sum(big, 40, tt[c], out), sum = 0;
        for (int i = 0; i < k; i++) sum += out[i];
        if (k < 0) printf("n=40 T=%d: no subset (%d table cells)\n", tt[c], 41 * (tt[c] + 1));
        else printf("n=40 T=%d: %d elements, sum %d (%d table cells)\n", tt[c], k, sum, 41 * (tt[c] + 1));
    }
    return 0;
}

/* Linear-time selection: Quickselect with median-of-medians pivots
 * (Blum, Floyd, Pratt, Rivest, Tarjan; Erickson, Algorithms, Section 1.8).
 * Usage: gcc -O2 -o main main.c && ./main K N1 N2 ...  -- prints the K-th smallest (1-based). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int calls; /* number of MOMSELECT calls */

static int cmp(const void *x, const void *y) { int a = *(const int *)x, b = *(const int *)y; return (a > b) - (a < b); }

/* Return the k-th smallest element of a[0..n-1] (1 <= k <= n). Does not modify a. */
static int mom_select(const int *a, int n, int k) {
    calls++;
    if (n <= 25) { /* brute force small inputs */
        int b[25];
        memcpy(b, a, n * sizeof(int));
        qsort(b, n, sizeof(int), cmp);
        return b[k - 1];
    }
    int m = (n + 4) / 5;
    int *medians = malloc(m * sizeof(int));
    for (int i = 0, g = 0; i < n; i += 5, g++) {
        int b[5], len = n - i < 5 ? n - i : 5;
        memcpy(b, a + i, len * sizeof(int));
        qsort(b, len, sizeof(int), cmp);
        medians[g] = b[len / 2]; /* median of each block of five */
    }
    int mom = mom_select(medians, m, m / 2); /* pivot */
    free(medians);
    int *less = malloc(n * sizeof(int)), *greater = malloc(n * sizeof(int));
    int nl = 0, ng = 0;
    for (int i = 0; i < n; i++) {
        if (a[i] < mom) less[nl++] = a[i];
        else if (a[i] > mom) greater[ng++] = a[i];
    }
    int ne = n - nl - ng, result;
    if (k <= nl) result = mom_select(less, nl, k);
    else if (k <= nl + ne) result = mom;
    else result = mom_select(greater, ng, k - nl - ne);
    free(less); free(greater);
    return result;
}

int main(int argc, char **argv) {
    printf("Median-of-medians selection\n");
    if (argc > 2) {
        int k = atoi(argv[1]), n = argc - 2;
        int *a = malloc(n * sizeof(int));
        for (int i = 0; i < n; i++) a[i] = atoi(argv[i + 2]);
        printf("%d-th smallest = %d\n", k, mom_select(a, n, k));
        free(a);
        return 0;
    }
    int small[] = {3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5};
    printf("[");
    for (int i = 0; i < 11; i++) printf(i ? ", %d" : "%d", small[i]);
    printf("] by rank: [");
    for (int k = 1; k <= 11; k++) printf(k > 1 ? ", %d" : "%d", mom_select(small, 11, k));
    printf("]\n");
    int a[1000], s[1000];
    for (int i = 0; i < 1000; i++) a[i] = s[i] = (i * 7919 + 13) % 10007;
    qsort(s, 1000, sizeof(int), cmp);
    int ks[] = {1, 250, 500, 501, 1000};
    for (int t = 0; t < 5; t++) {
        calls = 0;
        int v = mom_select(a, 1000, ks[t]);
        printf("n=1000 k=%d: %d (sorted check %d, %d calls)\n", ks[t], v, s[ks[t] - 1], calls);
    }
    return 0;
}

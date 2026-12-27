/* Scheduling classes (interval scheduling): greedy by earliest finish time
 * (Erickson, Algorithms, Section 4.2).
 * Usage: gcc -O2 -o main main.c && ./main S1 F1 S2 F2 ...  -- start and finish times (closed intervals). */
#include <stdio.h>
#include <stdlib.h>

#define MAXN 20
static int S[MAXN], F[MAXN], n;

/* By finish time, ties by index (qsort is not stable). */
static int by_finish(const void *x, const void *y) {
    int i = *(const int *)x, j = *(const int *)y;
    return F[i] != F[j] ? (F[i] < F[j] ? -1 : 1) : i - j;
}
static int by_start(const void *x, const void *y) {
    int i = *(const int *)x, j = *(const int *)y;
    return S[i] != S[j] ? (S[i] < S[j] ? -1 : 1) : i - j;
}

/* Largest set of pairwise disjoint classes, checking all 2^n subsets. */
static int brute_force(void) {
    int best = 0;
    for (long mask = 0; mask < (1L << n); mask++) {
        int chosen[MAXN], k = 0, ok = 1;
        for (int i = 0; i < n; i++) if (mask >> i & 1) chosen[k++] = i;
        qsort(chosen, k, sizeof(int), by_start);
        for (int t = 1; t < k; t++) if (S[chosen[t]] <= F[chosen[t - 1]]) ok = 0;
        if (ok && k > best) best = k;
    }
    return best;
}

int main(int argc, char **argv) {
    int ds[] = {1, 3, 0, 5, 3, 5, 6, 8, 8, 2, 12}, df[] = {4, 5, 6, 7, 9, 9, 10, 11, 12, 14, 16};
    if (argc > 2) {
        n = (argc - 1) / 2 > MAXN ? MAXN : (argc - 1) / 2;
        for (int i = 0; i < n; i++) { S[i] = atoi(argv[1 + 2 * i]); F[i] = atoi(argv[2 + 2 * i]); }
    } else {
        n = 11;
        for (int i = 0; i < n; i++) { S[i] = ds[i]; F[i] = df[i]; }
    }
    printf("Class scheduling (earliest finish time first)\nclasses:");
    for (int i = 0; i < n; i++) printf(" %d:[%d,%d]", i, S[i], F[i]);
    int order[MAXN], chosen[MAXN], k = 0;
    for (int i = 0; i < n; i++) order[i] = i;
    qsort(order, n, sizeof(int), by_finish);
    for (int t = 0; t < n; t++) { /* take the class if it starts after the last chosen one ends */
        int i = order[t];
        if (k == 0 || S[i] > F[chosen[k - 1]]) chosen[k++] = i;
    }
    printf("\ngreedy picks:");
    for (int t = 0; t < k; t++) printf(" %d:[%d,%d]", chosen[t], S[chosen[t]], F[chosen[t]]);
    printf("\ngreedy count %d, brute-force maximum %d\n", k, brute_force());
    return 0;
}

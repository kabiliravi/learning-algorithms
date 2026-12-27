/* Optimal binary search trees by dynamic programming, O(n^3) (Erickson, Algorithms, Section 3.9).
 * Usage: gcc -O2 -o main main.c && ./main [F1 F2 ...]  -- access frequencies of keys 1..n. */
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#define MAXN 128
static long cost[MAXN + 2][MAXN + 2];
static int root[MAXN + 2][MAXN + 2];

/* Fills cost[i][k] for keys i..k (1-based) and root[i][k], the smallest optimal root. */
static void optimal_bst(const int *f, int n) {
    long pre[MAXN + 1] = {0};
    for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + f[i]; /* F(i, k) = pre[k] - pre[i-1] */
    for (int i = 0; i < n + 2; i++)
        for (int k = 0; k < n + 2; k++) { cost[i][k] = 0; root[i][k] = 0; }
    for (int d = 0; d < n; d++) /* by increasing interval length k - i = d */
        for (int i = 1; i + d <= n; i++) {
            int k = i + d, best_r = 0;
            long best = LONG_MAX;
            for (int r = i; r <= k; r++) {
                long c = cost[i][r - 1] + cost[r + 1][k];
                if (c < best) { best = c; best_r = r; }
            }
            cost[i][k] = pre[k] - pre[i - 1] + best;
            root[i][k] = best_r;
        }
}

static void render(int i, int k) {
    if (i > k) { printf("-"); return; }
    int r = root[i][k];
    if (i == k) { printf("%d", r); return; }
    printf("%d(", r);
    render(i, r - 1);
    printf(", ");
    render(r + 1, k);
    printf(")");
}

static void run(const int *f, int n) {
    optimal_bst(f, n);
    printf("frequencies [");
    for (int i = 0; i < n; i++) printf(i ? ", %d" : "%d", f[i]);
    printf("]: optimal cost %ld, tree ", cost[1][n]);
    render(1, n);
    printf("\n");
}

int main(int argc, char **argv) {
    printf("Optimal binary search tree (dynamic programming); keys are 1..n\n");
    if (argc > 1) {
        int n = argc - 1 > MAXN ? MAXN : argc - 1, f[MAXN];
        for (int i = 0; i < n; i++) f[i] = atoi(argv[i + 1]);
        run(f, n);
        return 0;
    }
    int s1[] = {5, 2, 8, 1, 4, 9, 3}, s2[] = {1, 1, 1, 1, 1, 1, 1}, s3[] = {3, 1, 4, 1, 5, 9, 2, 6, 5, 3}, s4[] = {10};
    run(s1, 7); run(s2, 7); run(s3, 10); run(s4, 1);
    int f[60];
    for (int i = 0; i < 60; i++) f[i] = (i * 13) % 17 + 1;
    optimal_bst(f, 60);
    printf("n=60: optimal cost %ld, root %d\n", cost[1][60], root[1][60]);
    return 0;
}

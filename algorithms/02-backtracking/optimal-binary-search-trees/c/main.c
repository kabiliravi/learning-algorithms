/* Optimal binary search trees by backtracking (Erickson, Algorithms, Section 2.8).
 * Usage: gcc -O2 -o main main.c && ./main [F1 F2 ...]  -- access frequencies of keys 1..n. */
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

static long calls;

/* Minimum total cost sum f[x] * depth(x) of a BST on keys i..k (0-based, inclusive). */
static long opt_cost(const int *f, int i, int k) {
    calls++;
    if (i > k) return 0;
    long total = 0, best = LONG_MAX;
    for (int x = i; x <= k; x++) total += f[x]; /* every key is one level deeper than the root */
    for (int r = i; r <= k; r++) {
        long c = opt_cost(f, i, r - 1) + opt_cost(f, r + 1, k);
        if (c < best) best = c;
    }
    return total + best;
}

static void run(const int *f, int n) {
    calls = 0;
    long c = opt_cost(f, 0, n - 1);
    printf("frequencies [");
    for (int i = 0; i < n; i++) printf(i ? ", %d" : "%d", f[i]);
    printf("]: optimal cost %ld (%ld calls)\n", c, calls);
}

int main(int argc, char **argv) {
    printf("Optimal binary search tree (backtracking)\n");
    if (argc > 1) {
        int *f = malloc((argc - 1) * sizeof(int));
        for (int i = 1; i < argc; i++) f[i - 1] = atoi(argv[i]);
        run(f, argc - 1);
        free(f);
        return 0;
    }
    int s1[] = {5, 2, 8, 1, 4, 9, 3}, s2[] = {1, 1, 1, 1, 1, 1, 1}, s3[] = {3, 1, 4, 1, 5, 9, 2, 6, 5, 3}, s4[] = {10};
    run(s1, 7); run(s2, 7); run(s3, 10); run(s4, 1);
    return 0;
}

/* Longest increasing subsequence by backtracking, two formulations
 * (Erickson, Algorithms, Sections 2.6 and 2.7).
 * Usage: gcc -O2 -o main main.c && ./main [N1 N2 ...]  -- length of the LIS of the given integers. */
#include <stdio.h>
#include <stdlib.h>

static long calls;
static int max(int a, int b) { return a > b ? a : b; }

/* 'Is this next?': LIS of a[j..n) whose elements all exceed a[i] (i = -1 means -infinity). */
static int lis_bigger(const int *a, int n, int i, int j) {
    calls++;
    if (j == n) return 0;
    int skip = lis_bigger(a, n, i, j + 1);
    if (i == -1 || a[j] > a[i]) return max(skip, 1 + lis_bigger(a, n, j, j + 1));
    return skip;
}

/* 'What's next?': length of the longest increasing subsequence that starts with a[i]. */
static int lis_first(const int *a, int n, int i) {
    calls++;
    int best = 0;
    for (int j = i + 1; j < n; j++)
        if (i == -1 || a[j] > a[i]) best = max(best, lis_first(a, n, j));
    return 1 + best;
}

static void run(const int *a, int n) {
    printf("[");
    for (int i = 0; i < n; i++) printf(i ? ", %d" : "%d", a[i]);
    calls = 0;
    int x = lis_bigger(a, n, -1, 0);
    long c1 = calls;
    calls = 0;
    int y = lis_first(a, n, -1) - 1; /* the -infinity sentinel is not part of the answer */
    printf("]: LIS length %d (is-this-next %ld calls) = %d (what's-next %ld calls)\n", x, c1, y, calls);
}

int main(int argc, char **argv) {
    printf("Longest increasing subsequence (backtracking)\n");
    if (argc > 1) {
        int *a = malloc((argc - 1) * sizeof(int));
        for (int i = 1; i < argc; i++) a[i - 1] = atoi(argv[i]);
        run(a, argc - 1);
        free(a);
        return 0;
    }
    int s1[] = {3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5, 8, 9, 7}, s2[] = {5, 4, 3, 2, 1}, s3[] = {1, 2, 3, 4, 5, 6, 7, 8}, s4[] = {7};
    run(s1, 14); run(s2, 5); run(s3, 8); run(s4, 1); run(NULL, 0);
    return 0;
}

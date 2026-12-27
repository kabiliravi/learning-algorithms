/* Longest increasing subsequence by dynamic programming, both recurrences
 * (Erickson, Algorithms, Section 3.6).
 * Usage: gcc -O2 -o main main.c && ./main [N1 N2 ...] */
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

static int max(int a, int b) { return a > b ? a : b; }

/* First recurrence ('is this next?') over all O(n^2) pairs i < j. b[0] is -infinity. */
static int lis_bigger_table(const long long *b, int n) {
    int *t = calloc((size_t)(n + 1) * (n + 2), sizeof(int));
#define T(i, j) t[(size_t)(i) * (n + 2) + (j)]
    for (int j = n; j >= 1; j--) /* fill columns right to left */
        for (int i = 0; i < j; i++) {
            int skip = T(i, j + 1);
            T(i, j) = b[i] < b[j] ? max(skip, 1 + T(j, j + 1)) : skip;
        }
    int result = T(0, 1);
#undef T
    free(t);
    return result;
}

/* Second recurrence ('what's next?'); stores one LIS in seq and returns its length. */
static int lis_first_table(const long long *b, int n, long long *seq) {
    int *first = calloc(n + 1, sizeof(int));
    for (int i = n; i >= 0; i--) {
        int best = 0;
        for (int j = i + 1; j <= n; j++) if (b[j] > b[i]) best = max(best, first[j]);
        first[i] = 1 + best;
    }
    int len = 0;
    for (int i = 0; first[i] > 1;) {
        int j = i + 1;
        while (!(b[j] > b[i] && first[j] == first[i] - 1)) j++;
        seq[len++] = b[j];
        i = j;
    }
    free(first);
    return len;
}

static void print_ll(const long long *a, int n) {
    printf("[");
    for (int i = 0; i < n; i++) printf(i ? ", %lld" : "%lld", a[i]);
    printf("]");
}

static void run(const int *a, int n, int full) {
    long long *b = malloc((n + 1) * sizeof(long long)), *seq = malloc((n + 1) * sizeof(long long));
    b[0] = LLONG_MIN; /* -infinity sentinel */
    for (int i = 0; i < n; i++) b[i + 1] = a[i];
    int x = lis_bigger_table(b, n), y = lis_first_table(b, n, seq);
    if (full) {
        print_ll(b + 1, n);
        printf(": LIS length %d = %d, one LIS: ", x, y);
        print_ll(seq, y);
    } else {
        printf("n=1000 pseudo-random: LIS length %d = %d, starts ", x, y);
        print_ll(seq, 5);
    }
    printf("\n");
    free(b); free(seq);
}

int main(int argc, char **argv) {
    printf("Longest increasing subsequence (dynamic programming)\n");
    if (argc > 1) {
        int *a = malloc((argc - 1) * sizeof(int));
        for (int i = 1; i < argc; i++) a[i - 1] = atoi(argv[i]);
        run(a, argc - 1, 1);
        free(a);
        return 0;
    }
    int s1[] = {3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5, 8, 9, 7}, s2[] = {5, 4, 3, 2, 1}, s3[] = {1, 2, 3, 4, 5, 6, 7, 8}, s4[] = {7};
    run(s1, 14, 1); run(s2, 5, 1); run(s3, 8, 1); run(s4, 1, 1); run(NULL, 0, 1);
    static int big[1000];
    for (int i = 0; i < 1000; i++) big[i] = (i * 7919 + 13) % 10007;
    run(big, 1000, 0);
    return 0;
}

/* Storing files on tape: greedy order by length / frequency ratio (Erickson, Algorithms, Section 4.1).
 * Usage: gcc -O2 -o main main.c && ./main L1 F1 L2 F2 ...  -- length and access frequency of each file. */
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#define MAXN 10
static long len_[MAXN], freq_[MAXN];
static int n;

/* Sum over files k of F[k] * (length of everything up to and including k). */
static long cost(const int *order) {
    long total = 0, pos = 0;
    for (int t = 0; t < n; t++) { pos += len_[order[t]]; total += freq_[order[t]] * pos; }
    return total;
}

/* Increasing L/F; ties broken by index so the order matches a stable sort. */
static int cmp(const void *x, const void *y) {
    int i = *(const int *)x, j = *(const int *)y;
    long a = len_[i] * freq_[j], b = len_[j] * freq_[i];
    if (a != b) return a < b ? -1 : 1;
    return i - j;
}

/* Try every permutation to confirm the greedy order is optimal. */
static long brute_force(int *prefix, int size, int *used) {
    if (size == n) return cost(prefix);
    long best = LONG_MAX;
    for (int k = 0; k < n; k++) {
        if (!used[k]) {
            used[k] = 1;
            prefix[size] = k;
            long c = brute_force(prefix, size + 1, used);
            if (c < best) best = c;
            used[k] = 0;
        }
    }
    return best;
}

static void print_array(const long *a) {
    printf("[");
    for (int i = 0; i < n; i++) printf(i ? ", %ld" : "%ld", a[i]);
    printf("]");
}

static void run(void) {
    int identity[MAXN], order[MAXN], prefix[MAXN], used[MAXN] = {0};
    for (int i = 0; i < n; i++) identity[i] = order[i] = i;
    qsort(order, n, sizeof(int), cmp);
    long best = brute_force(prefix, 0, used);
    printf("lengths "); print_array(len_); printf(" frequencies "); print_array(freq_);
    printf("\n  given order cost %ld\n  greedy order [", cost(identity));
    for (int i = 0; i < n; i++) printf(i ? ", %d" : "%d", order[i]);
    printf("] cost %ld; brute-force optimum %ld\n", cost(order), best);
}

int main(int argc, char **argv) {
    printf("Storing files on tape\n");
    if (argc > 2) {
        n = (argc - 1) / 2 > MAXN ? MAXN : (argc - 1) / 2;
        for (int i = 0; i < n; i++) { len_[i] = atol(argv[1 + 2 * i]); freq_[i] = atol(argv[2 + 2 * i]); }
        run();
        return 0;
    }
    long l[] = {8, 3, 5, 2, 7, 4}, f1[] = {1, 1, 1, 1, 1, 1}, f2[] = {9, 1, 4, 1, 6, 2};
    n = 6;
    for (int i = 0; i < n; i++) { len_[i] = l[i]; freq_[i] = f1[i]; }
    run();
    for (int i = 0; i < n; i++) freq_[i] = f2[i];
    run();
    return 0;
}

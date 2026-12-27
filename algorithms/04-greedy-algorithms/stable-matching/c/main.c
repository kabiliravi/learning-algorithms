/* Stable matching: the Gale-Shapley (Boston Pool) algorithm (Erickson, Algorithms, Section 4.5).
 * Usage: gcc -O2 -o main main.c && ./main  -- runs built-in instances with doctors and hospitals proposing.
 * Preferences are lists of indices, most preferred first. */
#include <stdio.h>

#define N 4

/* Proposer-optimal stable matching; fills partner[] and returns the number of proposals. */
static int gale_shapley(int n, int prop[N][N], int recv[N][N], int *partner) {
    int rank[N][N], next[N] = {0}, holder[N], proposals = 0;
    for (int r = 0; r < n; r++) for (int pos = 0; pos < n; pos++) rank[r][recv[r][pos]] = pos;
    for (int i = 0; i < n; i++) holder[i] = partner[i] = -1;
    for (;;) {
        int p = -1;
        for (int i = 0; i < n && p == -1; i++) if (partner[i] == -1) p = i; /* lowest free proposer */
        if (p == -1) break;
        int r = prop[p][next[p]++];
        proposals++;
        if (holder[r] == -1) { holder[r] = p; partner[p] = r; }
        else if (rank[r][p] < rank[r][holder[r]]) { partner[holder[r]] = -1; holder[r] = p; partner[p] = r; }
    }
    return proposals;
}

static int index_of(const int *a, int n, int x) { for (int i = 0; i < n; i++) if (a[i] == x) return i; return -1; }

/* No doctor d and hospital h prefer each other to their assigned partners. */
static int is_stable(int n, const int *match_d, int dp[N][N], int hp[N][N]) {
    int match_h[N];
    for (int d = 0; d < n; d++) match_h[match_d[d]] = d;
    for (int d = 0; d < n; d++)
        for (int k = 0; k < index_of(dp[d], n, match_d[d]); k++) {
            int h = dp[d][k];
            if (index_of(hp[h], n, d) < index_of(hp[h], n, match_h[h])) return 0;
        }
    return 1;
}

static void show(int n, const int *m, const char *dn, const char *hn) {
    for (int d = 0; d < n; d++) printf(d ? " %c-%c" : "%c-%c", dn[d], hn[m[d]]);
}

static void run(int n, const char *dn, const char *hn, int dp[N][N], int hp[N][N]) {
    int m[N], mh[N], md[N];
    printf("doctors %s hospitals %s\n  doctors propose:   ", dn, hn);
    int k = gale_shapley(n, dp, hp, m);
    show(n, m, dn, hn);
    printf(" (%d proposals, stable: %s)\n  hospitals propose: ", k, is_stable(n, m, dp, hp) ? "yes" : "no");
    k = gale_shapley(n, hp, dp, mh);
    for (int h = 0; h < n; h++) md[mh[h]] = h;
    show(n, md, dn, hn);
    printf(" (%d proposals, stable: %s)\n", k, is_stable(n, md, dp, hp) ? "yes" : "no");
}

int main(void) {
    printf("Stable matching (Gale-Shapley)\n");
    int dp1[N][N] = {{0, 1, 2, 3}, {0, 2, 1, 3}, {1, 0, 3, 2}, {0, 3, 2, 1}};
    int hp1[N][N] = {{3, 2, 1, 0}, {0, 1, 3, 2}, {1, 3, 0, 2}, {2, 0, 1, 3}};
    int dp2[N][N] = {{0, 1, 2}, {1, 2, 0}, {2, 0, 1}};
    int hp2[N][N] = {{1, 2, 0}, {2, 0, 1}, {0, 1, 2}};
    run(4, "ABCD", "WXYZ", dp1, hp1);
    run(3, "ABC", "XYZ", dp2, hp2);
    return 0;
}

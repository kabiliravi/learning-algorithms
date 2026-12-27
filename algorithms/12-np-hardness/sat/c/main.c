/* Satisfiability by brute force: try all 2^n assignments (Erickson, Algorithms, Sections 12.5-12.6).
 * Usage: gcc -O2 -o main main.c && ./main  -- checks two built-in CNF formulas.
 * Literals are +i for x_i and -i for NOT x_i (0 ends a clause). A satisfying assignment is an NP certificate. */
#include <stdio.h>
#include <stdlib.h>

#define MAXC 8
#define MAXL 4

static int satisfies(const int *bits, int m, const int clauses[][MAXL]) {
    for (int c = 0; c < m; c++) {
        int ok = 0;
        for (int j = 0; j < MAXL && clauses[c][j] != 0; j++) {
            int l = clauses[c][j];
            if (bits[abs(l)] == (l > 0 ? 1 : 0)) { ok = 1; break; }
        }
        if (!ok) return 0;
    }
    return 1;
}

static void run(int n, int m, const int clauses[][MAXL]) {
    printf("formula over %d variables: ", n);
    for (int c = 0; c < m; c++) {
        printf(c ? " & (" : "(");
        for (int j = 0; j < MAXL && clauses[c][j] != 0; j++) {
            int l = clauses[c][j];
            if (j) printf(" | ");
            if (l > 0) printf("x%d", l); else printf("!x%d", -l);
        }
        printf(")");
    }
    printf("\n");
    int count = 0, found = 0, first[MAXC + 1] = {0}, bits[MAXC + 1];
    for (int mask = 0; mask < (1 << n); mask++) {
        bits[0] = 0;
        for (int i = 1; i <= n; i++) bits[i] = (mask >> (n - i)) & 1; /* x1 is the high bit */
        if (satisfies(bits, m, clauses)) {
            count++;
            if (!found) { found = 1; for (int i = 0; i <= n; i++) first[i] = bits[i]; }
        }
    }
    printf("  %d of %d assignments satisfy it\n", count, 1 << n);
    if (!found) { printf("  UNSATISFIABLE\n"); return; }
    printf("  first satisfying assignment:");
    for (int i = 1; i <= n; i++) printf(" x%d=%d", i, first[i]);
    printf("\n");
}

int main(void) {
    const int f1[][MAXL] = {{1, -2, 3, 0}, {-1, 2, 0}, {2, 3, -4, 0}, {-3, -1, 0}, {4, -2, 0}};
    const int f2[][MAXL] = {{1, 2, 0}, {-1, 2, 0}, {1, -2, 0}, {-1, -2, 0}};
    run(4, 5, f1);
    run(2, 4, f2);
    return 0;
}

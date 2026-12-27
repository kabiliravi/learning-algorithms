/* N Queens by backtracking (Erickson, Algorithms, Section 2.1).
 * Usage: gcc -O2 -o main main.c && ./main [N]  -- counts solutions for N (default 8), prints the first. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int count;      /* solutions found */
static int first[32];  /* first solution found */

/* q[0..r-1] holds legal queens in rows 0..r-1; try every column for row r. */
static void place_queens(int *q, int r, int n) {
    if (r == n) {
        if (count++ == 0) memcpy(first, q, n * sizeof(int));
        return;
    }
    for (int j = 0; j < n; j++) {
        int legal = 1;
        for (int i = 0; i < r && legal; i++)
            if (q[i] == j || q[i] == j + r - i || q[i] == j - r + i) legal = 0;
        if (legal) { q[r] = j; place_queens(q, r + 1, n); }
    }
}

int main(int argc, char **argv) {
    int n = argc > 1 ? atoi(argv[1]) : 8, q[32];
    printf("N Queens\n");
    for (int k = 1; k <= 10; k++) {
        count = 0;
        place_queens(q, 0, k);
        printf("n=%d: %d solutions\n", k, count);
    }
    count = 0;
    place_queens(q, 0, n);
    if (count > 0) {
        printf("first solution for n=%d (column of the queen in each row, 1-based): [", n);
        for (int i = 0; i < n; i++) printf(i ? ", %d" : "%d", first[i] + 1);
        printf("]\n");
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) printf(j ? " %s" : "%s", j == first[i] ? "Q" : ".");
            printf("\n");
        }
    }
    return 0;
}

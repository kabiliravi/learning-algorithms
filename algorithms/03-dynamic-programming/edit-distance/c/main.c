/* Edit distance (Levenshtein) by dynamic programming (Erickson, Algorithms, Section 3.7).
 * Usage: gcc -O2 -o main main.c && ./main [A B]  -- prints the distance and an optimal alignment. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int min3(int a, int b, int c) { int m = a < b ? a : b; return m < c ? m : c; }

static void run(const char *a, const char *b, int show_table) {
    int m = (int)strlen(a), n = (int)strlen(b);
    int *e = malloc((size_t)(m + 1) * (n + 1) * sizeof(int));
#define E(i, j) e[(size_t)(i) * (n + 1) + (j)]
    for (int i = 0; i <= m; i++) E(i, 0) = i;
    for (int j = 0; j <= n; j++) E(0, j) = j;
    for (int i = 1; i <= m; i++) /* row-major order: up, left and diagonal are ready */
        for (int j = 1; j <= n; j++)
            E(i, j) = min3(E(i, j - 1) + 1, E(i - 1, j) + 1, E(i - 1, j - 1) + (a[i - 1] != b[j - 1]));
    /* Walk back from (m, n), preferring diagonal, then deletion, then insertion. */
    char *top = malloc(m + n + 1), *bot = malloc(m + n + 1);
    int len = 0, i = m, j = n;
    while (i > 0 || j > 0) {
        if (i > 0 && j > 0 && E(i, j) == E(i - 1, j - 1) + (a[i - 1] != b[j - 1])) { i--; j--; top[len] = a[i]; bot[len] = b[j]; }
        else if (i > 0 && E(i, j) == E(i - 1, j) + 1) { i--; top[len] = a[i]; bot[len] = '-'; }
        else { j--; top[len] = '-'; bot[len] = b[j]; }
        len++;
    }
    printf("%s -> %s: distance %d\n  ", a, b, E(m, n));
    for (int k = len - 1; k >= 0; k--) putchar(top[k]);
    printf("\n  ");
    for (int k = len - 1; k >= 0; k--) putchar(bot[k]);
    printf("\n");
    if (show_table) {
        printf("      ");
        for (int c = 0; c < n; c++) printf("%3c", b[c]);
        printf("\n");
        for (int r = 0; r <= m; r++) {
            if (r > 0) printf("%3c", a[r - 1]); else printf("   ");
            for (int c = 0; c <= n; c++) printf("%3d", E(r, c));
            printf("\n");
        }
    }
#undef E
    free(e); free(top); free(bot);
}

int main(int argc, char **argv) {
    printf("Edit distance\n");
    if (argc == 3) { run(argv[1], argv[2], 1); return 0; }
    run("FOOD", "MONEY", 1);
    run("ALGORITHM", "ALTRUISTIC", 0);
    run("KITTEN", "SITTING", 0);
    run("", "ABC", 0);
    return 0;
}

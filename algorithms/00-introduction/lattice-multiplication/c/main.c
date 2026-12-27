/* Lattice multiplication (Erickson, Algorithms, Section 0.2).
 * Usage: gcc -O2 -o main main.c && ./main [X Y]  -- X and Y are non-negative decimal integers. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Returns a newly allocated decimal string holding a * b. */
static char *lattice_multiply(const char *a, const char *b) {
    int m = (int)strlen(a), n = (int)strlen(b);
    int *x = malloc(m * sizeof(int)), *y = malloc(n * sizeof(int));
    int *z = calloc(m + n, sizeof(int));
    for (int i = 0; i < m; i++) x[i] = a[m - 1 - i] - '0'; /* digit of 10^i */
    for (int j = 0; j < n; j++) y[j] = b[n - 1 - j] - '0';
    long long hold = 0;
    for (int k = 0; k < m + n; k++) { /* one diagonal per output digit */
        for (int i = 0; i < m; i++) {
            int j = k - i;
            if (j >= 0 && j < n) hold += x[i] * y[j];
        }
        z[k] = (int)(hold % 10);
        hold /= 10; /* carry into the next diagonal */
    }
    int top = m + n - 1;
    while (top > 0 && z[top] == 0) top--;
    char *out = malloc(top + 2);
    for (int k = top; k >= 0; k--) out[top - k] = (char)('0' + z[k]);
    out[top + 1] = '\0';
    free(x); free(y); free(z);
    return out;
}

int main(int argc, char **argv) {
    const char *defaults[][2] = {{"934", "314"}, {"1234", "5678"}, {"0", "99"},
                                 {"99999999999999999999", "99999999999999999999"}};
    printf("Lattice multiplication\n");
    if (argc == 3) {
        char *p = lattice_multiply(argv[1], argv[2]);
        printf("%s x %s = %s\n", argv[1], argv[2], p);
        free(p);
        return 0;
    }
    for (int t = 0; t < 4; t++) {
        char *p = lattice_multiply(defaults[t][0], defaults[t][1]);
        printf("%s x %s = %s\n", defaults[t][0], defaults[t][1], p);
        free(p);
    }
    return 0;
}

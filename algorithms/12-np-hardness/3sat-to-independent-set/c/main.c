/* The reduction 3SAT -> MaxIndependentSet (Erickson, Algorithms, Section 12.7).
 * Usage: gcc -O2 -o main main.c && ./main  -- reduces a built-in 3CNF formula and solves the graph by brute force.
 * One vertex per literal occurrence; a triangle per clause; an edge between every x and !x.
 * The formula is satisfiable iff the graph has an independent set of size k = number of clauses. */
#include <stdio.h>
#include <stdlib.h>

#define N_VARS 4
#define K 4
static const int CLAUSES[K][3] = {{1, 2, 3}, {2, -3, -4}, {-1, 3, 4}, {1, -2, -4}};

static void print_lit(int l) {
    if (l > 0) printf("x%d", l); else printf("!x%d", -l);
}

int main(void) {
    int n = 3 * K, vc[3 * K], vl[3 * K], adj[3 * K][3 * K] = {{0}}, edges = 0;
    for (int c = 0; c < K; c++) for (int j = 0; j < 3; j++) { vc[3 * c + j] = c; vl[3 * c + j] = CLAUSES[c][j]; }
    for (int a = 0; a < n; a++)
        for (int b = a + 1; b < n; b++)
            if (vc[a] == vc[b] || vl[a] == -vl[b]) { adj[a][b] = adj[b][a] = 1; edges++; }
    printf("3CNF formula: ");
    for (int c = 0; c < K; c++) {
        printf(c ? " & (" : "(");
        for (int j = 0; j < 3; j++) { if (j) printf(" | "); print_lit(CLAUSES[c][j]); }
        printf(")");
    }
    printf("\ngraph: %d vertices (one per literal), %d edges, target k = %d\n", n, edges, K);
    int best = -1, best_mask = 0;
    for (int mask = 0; mask < (1 << n); mask++) { /* brute-force MaxIndSet */
        int size = 0, independent = 1;
        for (int a = 0; a < n && independent; a++) {
            if (!(mask >> a & 1)) continue;
            size++;
            for (int b = a + 1; b < n; b++) if ((mask >> b & 1) && adj[a][b]) { independent = 0; break; }
        }
        if (independent && size > best) { best = size; best_mask = mask; }
    }
    printf("maximum independent set has size %d: ", best);
    int first = 1, value[N_VARS + 1] = {0}; /* unmentioned variables: false */
    for (int v = 0; v < n; v++) {
        if (!(best_mask >> v & 1)) continue;
        if (!first) printf(", ");
        print_lit(vl[v]);
        printf(" (clause %d)", vc[v]);
        first = 0;
        value[abs(vl[v])] = vl[v] > 0 ? 1 : 0;
    }
    printf("\n");
    if (best < K) { printf("size < k, so the formula is unsatisfiable\n"); return 0; }
    int ok = 1;
    for (int c = 0; c < K; c++) {
        int sat = 0;
        for (int j = 0; j < 3; j++) { int l = CLAUSES[c][j]; if (value[abs(l)] == (l > 0 ? 1 : 0)) sat = 1; }
        ok = ok && sat;
    }
    printf("size = k, so the formula is satisfiable:");
    for (int i = 1; i <= N_VARS; i++) printf(" x%d=%d", i, value[i]);
    printf(" (check: %s)\n", ok ? "satisfied" : "NOT satisfied");
    return 0;
}

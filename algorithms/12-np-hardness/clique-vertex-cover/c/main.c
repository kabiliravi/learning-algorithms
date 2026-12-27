/* Independent set, clique, and vertex cover are the same problem in disguise
 * (Erickson, Algorithms, Section 12.9).
 * Usage: gcc -O2 -o main main.c && ./main  -- brute-forces all three on a built-in graph.
 * S is independent in G <=> S is a clique in the complement <=> V \ S is a vertex cover of G. */
#include <stdio.h>

#define N 7
#define E 10
static const int EDGES[E][2] = {{0, 1}, {0, 2}, {1, 2}, {1, 3}, {2, 4}, {3, 4}, {3, 5}, {4, 6}, {5, 6}, {2, 3}};
static int adj[N][N];

static int size(int m) { int s = 0; for (int v = 0; v < N; v++) s += m >> v & 1; return s; }

static int all_pairs(int m, int want) {
    for (int a = 0; a < N; a++)
        for (int b = a + 1; b < N; b++)
            if ((m >> a & 1) && (m >> b & 1) && adj[a][b] != want) return 0;
    return 1;
}
static int independent(int m) { return all_pairs(m, 0); }
static int clique(int m) { return all_pairs(m, 1); }
static int cover(int m) {
    for (int i = 0; i < E; i++) if (!(m >> EDGES[i][0] & 1) && !(m >> EDGES[i][1] & 1)) return 0;
    return 1;
}

static int best_subset(int (*ok)(int), int maximize) {
    int best = -1;
    for (int mask = 0; mask < (1 << N); mask++)
        if (ok(mask) && (best == -1 || (maximize ? size(mask) > size(best) : size(mask) < size(best)))) best = mask;
    return best;
}

static void print_set(int m) {
    printf("size %d [", size(m));
    for (int v = 0, first = 1; v < N; v++) if (m >> v & 1) { printf(first ? "%d" : ", %d", v); first = 0; }
    printf("]");
}

int main(void) {
    for (int i = 0; i < E; i++) adj[EDGES[i][0]][EDGES[i][1]] = adj[EDGES[i][1]][EDGES[i][0]] = 1;
    printf("graph G: V=%d, E=%d; complement has %d edges\n", N, E, N * (N - 1) / 2 - E);
    int i = best_subset(independent, 1);
    printf("maximum independent set of G:   "); print_set(i); printf("\n");
    printf("maximum clique of complement:   "); print_set(best_subset(independent, 1)); printf("\n"); /* = independent in G */
    printf("minimum vertex cover of G:      "); print_set(best_subset(cover, 0)); printf("\n");
    int comp = ((1 << N) - 1) ^ i;
    printf("V minus the independent set:    "); print_set(comp); printf(" (is a cover: %s)\n", cover(comp) ? "yes" : "no");
    printf("maximum clique of G itself:     "); print_set(best_subset(clique, 1)); printf("\n");
    return 0;
}

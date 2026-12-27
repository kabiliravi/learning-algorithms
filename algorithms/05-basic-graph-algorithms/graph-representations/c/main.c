/* Graph representations: adjacency lists vs adjacency matrix (Erickson, Algorithms, Sections 5.3-5.4).
 * Usage: gcc -O2 -o main main.c && ./main  -- builds both structures for a sample undirected graph. */
#include <stdio.h>
#include <stdlib.h>

#define N 8
#define E 8

static int cmp(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }

int main(void) {
    int edges[E][2] = {{0, 1}, {0, 2}, {1, 2}, {1, 3}, {2, 4}, {3, 4}, {3, 5}, {6, 7}};
    int adj[N][N], deg[N] = {0}; /* adjacency lists (as arrays): O(V + E) entries used */
    int mat[N][N] = {{0}};       /* adjacency matrix: O(V^2) space */
    for (int i = 0; i < E; i++) {
        int u = edges[i][0], v = edges[i][1];
        adj[u][deg[u]++] = v;
        adj[v][deg[v]++] = u;
        mat[u][v] = mat[v][u] = 1;
    }
    for (int v = 0; v < N; v++) qsort(adj[v], deg[v], sizeof(int), cmp);
    printf("Undirected graph with V=%d, E=%d\nadjacency lists:\n", N, E);
    for (int v = 0; v < N; v++) {
        printf("  %d:", v);
        for (int k = 0; k < deg[v]; k++) printf(" %d", adj[v][k]);
        printf("\n");
    }
    printf("adjacency matrix:\n");
    for (int v = 0; v < N; v++) {
        printf("  ");
        for (int w = 0; w < N; w++) printf(w ? " %d" : "%d", mat[v][w]);
        printf("\n");
    }
    int total = 0;
    printf("degrees:");
    for (int v = 0; v < N; v++) { printf(" %d:%d", v, deg[v]); total += deg[v]; }
    printf("\nsum of degrees = %d = 2E\n", total);
    int queries[2][2] = {{3, 4}, {0, 5}};
    for (int q = 0; q < 2; q++) {
        int u = queries[q][0], v = queries[q][1], in_list = 0;
        for (int k = 0; k < deg[u]; k++) if (adj[u][k] == v) in_list = 1;
        printf("edge %d-%d? list: %s (scanned %d entries), matrix: %s (1 lookup)\n", u, v,
               in_list ? "yes" : "no", deg[u], mat[u][v] ? "yes" : "no");
    }
    printf("storage: lists %d cells, matrix %d cells\n", N + 2 * E, N * N);
    return 0;
}

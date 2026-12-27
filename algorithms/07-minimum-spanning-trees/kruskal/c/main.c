/* Kruskal's minimum spanning tree algorithm with union-find (Erickson, Algorithms, Section 7.5).
 * Usage: gcc -O2 -o main main.c && ./main  -- runs on a built-in weighted undirected graph.
 * Ties between equal weights are broken by edge index, which makes all weights distinct. */
#include <stdio.h>
#include <stdlib.h>

#define N 7
#define E 10
static const int EDGES[E][3] = {{0, 1, 4}, {0, 2, 1}, {1, 2, 2}, {1, 3, 5}, {2, 3, 8}, {2, 4, 10}, {3, 4, 2}, {3, 5, 6}, {4, 5, 3}, {5, 6, 1}};
static int parent[N], rank_[N];

static int find(int x) {
    while (parent[x] != x) { parent[x] = parent[parent[x]]; x = parent[x]; } /* path halving */
    return x;
}

static int by_weight(const void *a, const void *b) {
    int i = *(const int *)a, j = *(const int *)b;
    if (EDGES[i][2] != EDGES[j][2]) return EDGES[i][2] - EDGES[j][2];
    return i - j;
}

int main(void) {
    int order[E], total = 0, count = 0;
    for (int i = 0; i < N; i++) parent[i] = i;
    for (int i = 0; i < E; i++) order[i] = i;
    qsort(order, E, sizeof(int), by_weight);
    printf("Kruskal on V=%d, E=%d; edges in sorted order:\n", N, E);
    for (int k = 0; k < E; k++) {
        int i = order[k], u = EDGES[i][0], v = EDGES[i][1], w = EDGES[i][2];
        int ru = find(u), rv = find(v);
        if (ru == rv) { printf("  (%d,%d) w=%2d: useless (both ends in one component)\n", u, v, w); continue; }
        if (rank_[ru] < rank_[rv]) { int t = ru; ru = rv; rv = t; } /* union by rank */
        parent[rv] = ru;
        if (rank_[ru] == rank_[rv]) rank_[ru]++;
        count++;
        total += w;
        printf("  (%d,%d) w=%2d: safe -> add\n", u, v, w);
    }
    printf("MST has %d edges, total weight %d\n", count, total);
    return 0;
}

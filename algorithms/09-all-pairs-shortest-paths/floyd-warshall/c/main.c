/* Floyd-Warshall all-pairs shortest paths (Erickson, Algorithms, Section 9.8).
 * Usage: gcc -O2 -o main main.c && ./main  -- runs on a built-in directed graph with negative edges.
 * dist[u][v] after round r = shortest path from u to v whose intermediate vertices are all < r. */
#include <stdio.h>

#define N 5
#define E 10
#define INF (1LL << 40)
static const int EDGES[E][3] = {{0, 1, 6}, {0, 2, 7}, {1, 2, 8}, {1, 3, 5}, {1, 4, -4}, {2, 3, -3}, {2, 4, 9}, {3, 1, -2}, {4, 0, 2}, {4, 3, 7}};

static void show(long long d[N][N]) {
    printf("       ");
    for (int v = 0; v < N; v++) printf("%5d", v);
    printf("\n");
    for (int u = 0; u < N; u++) {
        printf("  %3d: ", u);
        for (int v = 0; v < N; v++) {
            if (d[u][v] >= INF / 2) printf("%5s", "inf"); else printf("%5lld", d[u][v]);
        }
        printf("\n");
    }
}

int main(void) {
    long long dist[N][N];
    int next[N][N]; /* first hop on a shortest u->v path */
    for (int u = 0; u < N; u++)
        for (int v = 0; v < N; v++) { dist[u][v] = u == v ? 0 : INF; next[u][v] = u == v ? v : -1; }
    for (int i = 0; i < E; i++) { dist[EDGES[i][0]][EDGES[i][1]] = EDGES[i][2]; next[EDGES[i][0]][EDGES[i][1]] = EDGES[i][1]; }
    for (int r = 0; r < N; r++) /* allow r as an intermediate vertex */
        for (int u = 0; u < N; u++)
            for (int v = 0; v < N; v++)
                if (dist[u][r] < INF / 2 && dist[r][v] < INF / 2 && dist[u][r] + dist[r][v] < dist[u][v]) {
                    dist[u][v] = dist[u][r] + dist[r][v];
                    next[u][v] = next[u][r];
                }
    printf("Floyd-Warshall on V=%d, E=%d\n", N, E);
    for (int v = 0; v < N; v++) if (dist[v][v] < 0) { printf("negative cycle detected (dist[v][v] < 0)\n"); return 0; }
    show(dist);
    const int pairs[2][2] = {{2, 0}, {3, 4}};
    for (int p = 0; p < 2; p++) {
        int s = pairs[p][0], t = pairs[p][1];
        printf("path %d ~> %d: %d", s, t, s);
        for (int x = s; x != t;) { x = next[x][t]; printf(" -> %d", x); }
        printf(" (length %lld)\n", dist[s][t]);
    }
    return 0;
}

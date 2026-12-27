/* Johnson's all-pairs shortest paths: reweight with Bellman-Ford potentials, then run
 * Dijkstra from every vertex (Erickson, Algorithms, Section 9.3).
 * Usage: gcc -O2 -o main main.c && ./main  -- runs on a built-in directed graph with negative edges. */
#include <stdio.h>

#define N 5
#define E 10
#define INF (1LL << 40)
static const int EDGES[E][3] = {{0, 1, 6}, {0, 2, 7}, {1, 2, 8}, {1, 3, 5}, {1, 4, -4}, {2, 3, -3}, {2, 4, 9}, {3, 1, -2}, {4, 0, 2}, {4, 3, 7}};
static long long h[N], w2[E];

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

static int potentials(void) { /* Bellman-Ford from a new vertex q with 0-weight edges to every vertex */
    for (int v = 0; v < N; v++) h[v] = 0;
    for (int r = 0; r < N; r++)
        for (int i = 0; i < E; i++)
            if (h[EDGES[i][0]] + EDGES[i][2] < h[EDGES[i][1]]) h[EDGES[i][1]] = h[EDGES[i][0]] + EDGES[i][2];
    for (int i = 0; i < E; i++) if (h[EDGES[i][0]] + EDGES[i][2] < h[EDGES[i][1]]) return 0;
    return 1;
}

static void dijkstra(int s, long long dist[N]) { /* on the reweighted edges w2 */
    int done[N] = {0};
    for (int v = 0; v < N; v++) dist[v] = INF;
    dist[s] = 0;
    for (int step = 0; step < N; step++) {
        int u = -1;
        for (int x = 0; x < N; x++) if (!done[x] && dist[x] < INF && (u == -1 || dist[x] < dist[u])) u = x;
        if (u == -1) break;
        done[u] = 1;
        for (int i = 0; i < E; i++)
            if (EDGES[i][0] == u && dist[u] + w2[i] < dist[EDGES[i][1]]) dist[EDGES[i][1]] = dist[u] + w2[i];
    }
}

int main(void) {
    printf("Johnson on V=%d, E=%d\n", N, E);
    if (!potentials()) { printf("negative cycle detected\n"); return 0; }
    printf("potentials h = [");
    for (int v = 0; v < N; v++) printf(v ? ", %lld" : "%lld", h[v]);
    printf("]\nreweighted edges: ");
    for (int i = 0; i < E; i++) {
        int u = EDGES[i][0], v = EDGES[i][1], w = EDGES[i][2];
        w2[i] = w + h[u] - h[v]; /* w'(u->v) = h(u) + w(u->v) - h(v) >= 0 */
        printf(i ? ", %d->%d:%d=>%lld" : "%d->%d:%d=>%lld", u, v, w, w2[i]);
    }
    printf("\n");
    long long dist[N][N];
    for (int s = 0; s < N; s++) {
        dijkstra(s, dist[s]);
        for (int v = 0; v < N; v++) if (dist[s][v] < INF) dist[s][v] = dist[s][v] - h[s] + h[v]; /* undo the reweighting */
    }
    printf("distances:\n");
    show(dist);
    return 0;
}

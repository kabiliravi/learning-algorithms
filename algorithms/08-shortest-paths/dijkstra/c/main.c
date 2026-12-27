/* Dijkstra's single-source shortest-path algorithm (Erickson, Algorithms, Section 8.6).
 * Usage: gcc -O2 -o main main.c && ./main [S]  -- source vertex S (default 0).
 * The graph is the shared undirected sample (each edge usable in both directions, all
 * weights non-negative). The priority queue is a linear scan; ties go to the smaller vertex. */
#include <stdio.h>
#include <stdlib.h>

#define N 7
#define E 10
#define INF 1000000000
static const int EDGES[E][3] = {{0, 1, 4}, {0, 2, 1}, {1, 2, 2}, {1, 3, 5}, {2, 3, 8}, {2, 4, 10}, {3, 4, 2}, {3, 5, 6}, {4, 5, 3}, {5, 6, 1}};

int main(int argc, char **argv) {
    int s = argc > 1 ? atoi(argv[1]) : 0;
    int adjv[N][2 * E], adjw[N][2 * E], deg[N] = {0}, dist[N], pred[N], done[N] = {0};
    for (int i = 0; i < E; i++) {
        int u = EDGES[i][0], v = EDGES[i][1], w = EDGES[i][2];
        adjv[u][deg[u]] = v; adjw[u][deg[u]++] = w;
        adjv[v][deg[v]] = u; adjw[v][deg[v]++] = w;
    }
    for (int v = 0; v < N; v++) { dist[v] = INF; pred[v] = -1; }
    dist[s] = 0;
    printf("Dijkstra from %d\n", s);
    for (int step = 0; step < N; step++) {
        int u = -1;
        for (int x = 0; x < N; x++) /* EXTRACTMIN */
            if (!done[x] && dist[x] < INF && (u == -1 || dist[x] < dist[u])) u = x;
        if (u == -1) break;
        done[u] = 1;
        char buf[256];
        int len = 0;
        buf[0] = '\0';
        for (int k = 0; k < deg[u]; k++) { /* relax every tense edge out of u */
            int v = adjv[u][k], w = adjw[u][k];
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pred[v] = u;
                len += snprintf(buf + len, sizeof buf - len, len ? ", %d:%d" : "%d:%d", v, dist[v]);
            }
        }
        printf("  scan %d (dist %d); relaxed %s\n", u, dist[u], len ? buf : "nothing");
    }
    printf("shortest path tree:\n");
    for (int v = 0; v < N; v++) {
        if (dist[v] == INF) { printf("  %d: unreachable\n", v); continue; }
        int path[N], m = 0;
        for (int x = v;; x = pred[x]) { path[m++] = x; if (x == s) break; }
        printf("  %d: dist %2d, path ", v, dist[v]);
        for (int i = m - 1; i >= 0; i--) printf(i == m - 1 ? "%d" : " -> %d", path[i]);
        printf("\n");
    }
    return 0;
}

/* Breadth-first search: shortest paths in an unweighted directed graph (Erickson, Algorithms, Section 8.4).
 * Usage: gcc -O2 -o main main.c && ./main [S]  -- source vertex S (default 0). */
#include <stdio.h>
#include <stdlib.h>

#define N 8
#define E 10
static const int EDGES[E][2] = {{0, 1}, {0, 2}, {1, 3}, {2, 3}, {2, 4}, {3, 5}, {4, 5}, {5, 6}, {4, 6}, {6, 0}};

int main(int argc, char **argv) {
    int s = argc > 1 ? atoi(argv[1]) : 0;
    int adj[N][N], deg[N] = {0}, dist[N], pred[N], queue[N], head = 0, tail = 0;
    for (int i = 0; i < E; i++) adj[EDGES[i][0]][deg[EDGES[i][0]]++] = EDGES[i][1];
    for (int v = 0; v < N; v++) dist[v] = pred[v] = -1; /* -1 = infinity */
    dist[s] = 0;
    queue[tail++] = s;
    while (head < tail) {
        int u = queue[head++];
        for (int k = 0; k < deg[u]; k++) {
            int v = adj[u][k];
            if (dist[v] == -1) { dist[v] = dist[u] + 1; pred[v] = u; queue[tail++] = v; }
        }
    }
    printf("BFS shortest paths from %d (V=%d, E=%d)\n", s, N, E);
    for (int v = 0; v < N; v++) {
        if (dist[v] == -1) { printf("  %d: unreachable\n", v); continue; }
        int path[N], m = 0;
        for (int x = v;; x = pred[x]) { path[m++] = x; if (x == s) break; }
        printf("  %d: dist %d, path ", v, dist[v]);
        for (int i = m - 1; i >= 0; i--) printf(i == m - 1 ? "%d" : " -> %d", path[i]);
        printf("\n");
    }
    return 0;
}

/* Single-source shortest paths in a DAG: relax edges in topological order
 * (Erickson, Algorithms, Section 8.5). Negative edge weights are fine.
 * Usage: gcc -O2 -o main main.c && ./main [S]  -- source vertex S (default 0). */
#include <stdio.h>
#include <stdlib.h>

#define N 8
#define E 12
static const int EDGES[E][3] = {{0, 1, 5}, {0, 2, 3}, {1, 2, 2}, {1, 3, 1}, {2, 3, 7}, {2, 4, 4}, {2, 5, 2},
                                {3, 4, -1}, {3, 5, 1}, {4, 5, -2}, {6, 0, 1}, {6, 7, 4}};
static int adjv[N][N], adjw[N][N], deg[N], seen[N], post[N], npost;

static void dfs(int v) { /* topological order = reverse DFS postorder */
    seen[v] = 1;
    for (int k = 0; k < deg[v]; k++) if (!seen[adjv[v][k]]) dfs(adjv[v][k]);
    post[npost++] = v;
}

int main(int argc, char **argv) {
    int s = argc > 1 ? atoi(argv[1]) : 0;
    for (int i = 0; i < E; i++) {
        int u = EDGES[i][0];
        adjv[u][deg[u]] = EDGES[i][1];
        adjw[u][deg[u]++] = EDGES[i][2];
    }
    for (int v = 0; v < N; v++) if (!seen[v]) dfs(v);
    int order[N], dist[N], finite[N] = {0}, pred[N];
    for (int i = 0; i < N; i++) { order[i] = post[N - 1 - i]; pred[i] = -1; }
    dist[s] = 0;
    finite[s] = 1;
    for (int i = 0; i < N; i++) {
        int u = order[i];
        if (!finite[u]) continue;
        for (int k = 0; k < deg[u]; k++) { /* relax every tense edge out of u */
            int v = adjv[u][k], w = adjw[u][k];
            if (!finite[v] || dist[u] + w < dist[v]) { dist[v] = dist[u] + w; finite[v] = 1; pred[v] = u; }
        }
    }
    printf("DAG shortest paths from %d; topological order [", s);
    for (int i = 0; i < N; i++) printf(i ? ", %d" : "%d", order[i]);
    printf("]\n");
    for (int v = 0; v < N; v++) {
        if (!finite[v]) { printf("  %d: unreachable\n", v); continue; }
        int path[N], m = 0;
        for (int x = v;; x = pred[x]) { path[m++] = x; if (x == s) break; }
        printf("  %d: dist %2d, path ", v, dist[v]);
        for (int i = m - 1; i >= 0; i--) printf(i == m - 1 ? "%d" : " -> %d", path[i]);
        printf("\n");
    }
    return 0;
}

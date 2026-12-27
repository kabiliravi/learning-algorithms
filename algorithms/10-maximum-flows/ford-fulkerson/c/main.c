/* Ford-Fulkerson maximum flow with depth-first augmenting paths, plus the minimum cut
 * read off the final residual graph (Erickson, Algorithms, Sections 10.1-10.4).
 * Usage: gcc -O2 -o main main.c && ./main  -- runs on a built-in flow network, s = 0, t = 5. */
#include <stdio.h>

#define N 6
#define E 10
#define S 0
#define T 5
static const int EDGES[E][3] = {{0, 1, 16}, {0, 2, 13}, {1, 2, 10}, {2, 1, 4}, {1, 3, 12}, {3, 2, 9}, {2, 4, 14}, {4, 3, 7}, {3, 5, 20}, {4, 5, 4}};
static int res[N][N], parent[N], seen[N]; /* residual capacities */

static int go(int u) {
    seen[u] = 1;
    if (u == T) return 1;
    for (int v = 0; v < N; v++)
        if (res[u][v] > 0 && !seen[v]) { parent[v] = u; if (go(v)) return 1; }
    return 0;
}

/* Any s->t path in the residual graph (neighbors tried in increasing order); returns its length. */
static int dfs_path(int path[N]) {
    for (int v = 0; v < N; v++) seen[v] = 0;
    if (!go(S)) return 0;
    int rev[N], m = 0;
    for (int x = T;; x = parent[x]) { rev[m++] = x; if (x == S) break; }
    for (int i = 0; i < m; i++) path[i] = rev[m - 1 - i];
    return m;
}

int main(void) {
    for (int i = 0; i < E; i++) res[EDGES[i][0]][EDGES[i][1]] += EDGES[i][2];
    printf("Ford-Fulkerson on V=%d, E=%d, s=%d, t=%d\n", N, E, S, T);
    int total = 0, path[N], m;
    while ((m = dfs_path(path)) > 0) {
        int b = 1 << 30;
        for (int i = 0; i + 1 < m; i++) if (res[path[i]][path[i + 1]] < b) b = res[path[i]][path[i + 1]]; /* bottleneck */
        for (int i = 0; i + 1 < m; i++) { res[path[i]][path[i + 1]] -= b; res[path[i + 1]][path[i]] += b; }
        total += b;
        printf("  augment ");
        for (int i = 0; i < m; i++) printf(i ? " -> %d" : "%d", path[i]);
        printf(" by %d (flow now %d)\n", b, total);
    }
    printf("maximum flow value |f*| = %d\n", total);
    int reach[N] = {0}, stack[N], top = 0; /* S side = reachable from s in the residual graph */
    reach[S] = 1;
    stack[top++] = S;
    while (top > 0) {
        int u = stack[--top];
        for (int v = 0; v < N; v++) if (res[u][v] > 0 && !reach[v]) { reach[v] = 1; stack[top++] = v; }
    }
    printf("minimum cut: S = [");
    for (int v = 0, first = 1; v < N; v++) if (reach[v]) { printf(first ? "%d" : ", %d", v); first = 0; }
    printf("], T = [");
    for (int v = 0, first = 1; v < N; v++) if (!reach[v]) { printf(first ? "%d" : ", %d", v); first = 0; }
    printf("]\n  cut edges: ");
    int cap = 0, first = 1;
    for (int i = 0; i < E; i++)
        if (reach[EDGES[i][0]] && !reach[EDGES[i][1]]) {
            printf(first ? "%d->%d (cap %d)" : ", %d->%d (cap %d)", EDGES[i][0], EDGES[i][1], EDGES[i][2]);
            cap += EDGES[i][2];
            first = 0;
        }
    printf("\n  cut capacity ||S,T|| = %d\n", cap);
    return 0;
}

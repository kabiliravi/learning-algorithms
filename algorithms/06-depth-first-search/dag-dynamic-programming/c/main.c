/* Dynamic programming in DAGs: longest path to a target and number of paths,
 * evaluated in DFS postorder (Erickson, Algorithms, Section 6.4).
 * Usage: gcc -O2 -o main main.c && ./main [S T]  -- source and target vertices (default 0 and 4). */
#include <stdio.h>
#include <stdlib.h>

#define N 9
#define E 11
static const int EDGES[E][3] = {{0, 1, 3}, {0, 2, 2}, {1, 3, 4}, {2, 3, 1}, {3, 4, 2}, {2, 5, 7}, {5, 4, 1}, {6, 5, 2}, {6, 7, 3}, {7, 4, 5}, {4, 8, 1}};
static int adjv[N][N], adjw[N][N], deg[N];
static int llp[N], has[N], next_[N], done[N], t;
static long paths[N];

static void dfs(int v) { /* memoized recursion = DP in postorder */
    done[v] = 1;
    next_[v] = -1;
    if (v == t) { llp[v] = 0; has[v] = 1; paths[v] = 1; return; }
    for (int k = 0; k < deg[v]; k++) {
        int w = adjv[v][k], wt = adjw[v][k];
        if (!done[w]) dfs(w);
        paths[v] += paths[w];
        if (has[w] && (!has[v] || wt + llp[w] > llp[v])) { llp[v] = wt + llp[w]; has[v] = 1; next_[v] = w; }
    }
}

int main(int argc, char **argv) {
    int s = 0;
    t = 4;
    if (argc == 3) { s = atoi(argv[1]); t = atoi(argv[2]); }
    for (int i = 0; i < E; i++) {
        int u = EDGES[i][0];
        adjv[u][deg[u]] = EDGES[i][1];
        adjw[u][deg[u]++] = EDGES[i][2];
    }
    for (int v = 0; v < N; v++) if (!done[v]) dfs(v);
    printf("Longest paths to t=%d in a weighted DAG with V=%d, E=%d\n", t, N, E);
    for (int v = 0; v < N; v++) {
        char buf[16];
        if (has[v]) snprintf(buf, sizeof buf, "%d", llp[v]); else snprintf(buf, sizeof buf, "-inf");
        printf("  LLP(%d) = %4s, paths to t = %ld\n", v, buf, paths[v]);
    }
    if (!has[s]) { printf("no path from %d to %d\n", s, t); return 0; }
    printf("longest path %d ~> %d: %d", s, t, s);
    for (int v = s; v != t;) { v = next_[v]; printf(" -> %d", v); }
    printf(" (length %d)\n", llp[s]);
    return 0;
}

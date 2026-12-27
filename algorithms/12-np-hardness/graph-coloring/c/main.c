/* 3-coloring by backtracking (Erickson, Algorithms, Section 12.10).
 * Usage: gcc -O2 -o main main.c && ./main  -- tries to 3-color three built-in graphs.
 * Vertices are colored in index order, colors tried in order 0, 1, 2. */
#include <stdio.h>

#define MAXN 16
static const char *NAMES[3] = {"red", "green", "blue"};
static int n, adj[MAXN][MAXN], deg[MAXN], color[MAXN];
static long calls;

static int extend(int v) {
    calls++;
    if (v == n) return 1;
    for (int c = 0; c < 3; c++) {
        int ok = 1;
        for (int k = 0; k < deg[v]; k++) if (color[adj[v][k]] == c) ok = 0;
        if (ok) { color[v] = c; if (extend(v + 1)) return 1; }
    }
    color[v] = -1;
    return 0;
}

static void run(const char *name, int size, const int edges[][2], int m) {
    n = size;
    for (int v = 0; v < n; v++) { deg[v] = 0; color[v] = -1; }
    for (int i = 0; i < m; i++) {
        int u = edges[i][0], v = edges[i][1];
        adj[u][deg[u]++] = v;
        adj[v][deg[v]++] = u;
    }
    calls = 0;
    if (!extend(0)) { printf("%s: NOT 3-colorable (%ld recursive calls)\n", name, calls); return; }
    printf("%s: 3-colorable (%ld recursive calls)\n  ", name, calls);
    for (int v = 0; v < n; v++) printf(v ? ", %d=%s" : "%d=%s", v, NAMES[color[v]]);
    printf("\n");
}

int main(void) {
    const int petersen[][2] = {{0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 0}, {0, 5}, {1, 6}, {2, 7}, {3, 8}, {4, 9}, {5, 7}, {7, 9}, {9, 6}, {6, 8}, {8, 5}};
    const int k4[][2] = {{0, 1}, {0, 2}, {0, 3}, {1, 2}, {1, 3}, {2, 3}};
    const int wheel[][2] = {{0, 1}, {0, 2}, {0, 3}, {0, 4}, {0, 5}, {1, 2}, {2, 3}, {3, 4}, {4, 5}, {5, 1}};
    run("Petersen graph", 10, petersen, 15);
    run("K4", 4, k4, 6);
    run("wheel W5 (hub 0 + 5-cycle)", 6, wheel, 10);
    return 0;
}

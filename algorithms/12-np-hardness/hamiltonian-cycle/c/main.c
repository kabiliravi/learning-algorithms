/* Hamiltonian cycle by backtracking (Erickson, Algorithms, Section 12.11).
 * Usage: gcc -O2 -o main main.c && ./main  -- searches two built-in graphs.
 * Extends a path from vertex 0, trying neighbors in increasing order, and counts recursive calls. */
#include <stdio.h>

#define MAXN 16
static int n, adj[MAXN][MAXN], path[MAXN + 1], len, used[MAXN];
static long calls;

static int extend(void) {
    calls++;
    int u = path[len - 1];
    if (len == n) return adj[u][0]; /* close the cycle */
    for (int v = 0; v < n; v++) { /* scanning the matrix row = neighbors in increasing order */
        if (!adj[u][v] || used[v]) continue;
        used[v] = 1;
        path[len++] = v;
        if (extend()) return 1;
        len--;
        used[v] = 0;
    }
    return 0;
}

static void run(const char *name, int size, const int edges[][2], int m) {
    n = size;
    for (int u = 0; u < n; u++) { used[u] = 0; for (int v = 0; v < n; v++) adj[u][v] = 0; }
    for (int i = 0; i < m; i++) adj[edges[i][0]][edges[i][1]] = adj[edges[i][1]][edges[i][0]] = 1;
    path[0] = 0;
    len = 1;
    used[0] = 1;
    calls = 0;
    if (!extend()) { printf("%s: no Hamiltonian cycle (%ld recursive calls)\n", name, calls); return; }
    printf("%s: Hamiltonian cycle ", name);
    for (int i = 0; i < n; i++) printf("%d -> ", path[i]);
    printf("0 (%ld recursive calls)\n", calls);
}

int main(void) {
    const int cube[][2] = {{0, 1}, {1, 3}, {3, 2}, {2, 0}, {4, 5}, {5, 7}, {7, 6}, {6, 4}, {0, 4}, {1, 5}, {2, 6}, {3, 7}};
    const int petersen[][2] = {{0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 0}, {0, 5}, {1, 6}, {2, 7}, {3, 8}, {4, 9}, {5, 7}, {7, 9}, {9, 6}, {6, 8}, {8, 5}};
    run("cube Q3", 8, cube, 12);
    run("Petersen graph", 10, petersen, 15);
    return 0;
}

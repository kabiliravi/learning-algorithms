/* Detecting directed cycles with depth-first search (Erickson, Algorithms, Section 6.2).
 * Usage: gcc -O2 -o main main.c && ./main  -- checks a cyclic graph and a DAG; prints a cycle if one exists. */
#include <stdio.h>

#define MAXN 16
enum { NEW, ACTIVE, FINISHED };
static int adj[MAXN][MAXN], deg[MAXN], status_[MAXN], parent[MAXN];
static int cycle[MAXN + 1], ncycle;

/* Returns 1 if a cycle is found below v (and stores it in cycle[]). */
static int dfs(int v) {
    status_[v] = ACTIVE;
    for (int k = 0; k < deg[v]; k++) {
        int w = adj[v][k];
        if (status_[w] == ACTIVE) { /* back edge v->w closes a cycle */
            int rev[MAXN + 1], m = 0, x = v;
            rev[m++] = v;
            while (x != w) { x = parent[x]; rev[m++] = x; }
            ncycle = 0;
            for (int i = m - 1; i >= 0; i--) cycle[ncycle++] = rev[i];
            cycle[ncycle++] = w;
            return 1;
        }
        if (status_[w] == NEW) {
            parent[w] = v;
            if (dfs(w)) return 1;
        }
    }
    status_[v] = FINISHED;
    return 0;
}

static void run(const char *name, int n, const int (*edges)[2], int m) {
    for (int v = 0; v < n; v++) { deg[v] = 0; status_[v] = NEW; }
    for (int i = 0; i < m; i++) adj[edges[i][0]][deg[edges[i][0]]++] = edges[i][1];
    int found = 0;
    for (int v = 0; v < n && !found; v++) if (status_[v] == NEW) found = dfs(v);
    if (!found) { printf("%s: acyclic (a DAG)\n", name); return; }
    printf("%s: cycle ", name);
    for (int i = 0; i < ncycle; i++) printf(i ? " -> %d" : "%d", cycle[i]);
    printf("\n");
}

int main(void) {
    const int g1[][2] = {{0, 1}, {0, 2}, {0, 4}, {0, 5}, {1, 3}, {2, 3}, {2, 6}, {3, 4}, {4, 1}, {5, 6}, {6, 7}, {7, 5}};
    const int g2[][2] = {{0, 1}, {0, 2}, {1, 3}, {2, 3}, {3, 4}, {2, 5}, {5, 4}, {6, 5}, {6, 7}, {7, 4}};
    const int g3[][2] = {{0, 1}, {1, 1}};
    printf("Directed cycle detection\n");
    run("cyclic", 8, g1, 12);
    run("dag", 8, g2, 10);
    run("self-loop", 2, g3, 2);
    return 0;
}

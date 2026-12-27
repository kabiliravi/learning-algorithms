/* Strong components in linear time: Kosaraju and Sharir's two-pass algorithm
 * (Erickson, Algorithms, Sections 6.5-6.6).
 * Usage: gcc -O2 -o main main.c && ./main  -- runs on a built-in directed graph. */
#include <stdio.h>
#include <stdlib.h>

#define N 8
#define E 10
static const int EDGES[E][2] = {{0, 1}, {1, 2}, {2, 0}, {2, 3}, {3, 4}, {4, 5}, {5, 3}, {6, 5}, {6, 7}, {7, 6}};
static int adj[N][N], deg[N], radj[N][N], rdeg[N], seen[N], stack_[N], top, root[N];
static int comp[N], ncomp;

static int cmp(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }

static void dfs_rev(int v) { /* pass 1: DFS of rev(G), pushing vertices in postorder */
    seen[v] = 1;
    for (int k = 0; k < rdeg[v]; k++) if (!seen[radj[v][k]]) dfs_rev(radj[v][k]);
    stack_[top++] = v;
}

static void label(int v, int r) {
    root[v] = r;
    comp[ncomp++] = v;
    for (int k = 0; k < deg[v]; k++) if (root[adj[v][k]] == -1) label(adj[v][k], r);
}

int main(void) {
    for (int i = 0; i < E; i++) {
        int u = EDGES[i][0], v = EDGES[i][1];
        adj[u][deg[u]++] = v;
        radj[v][rdeg[v]++] = u;
    }
    for (int v = 0; v < N; v++) if (!seen[v]) dfs_rev(v);
    int cid[N], comps[N][N], csize[N], nc = 0;
    for (int v = 0; v < N; v++) root[v] = -1;
    while (top > 0) { /* pass 2: each search in G peels off one sink component */
        int v = stack_[--top];
        if (root[v] == -1) {
            ncomp = 0;
            label(v, v);
            qsort(comp, ncomp, sizeof(int), cmp);
            for (int i = 0; i < ncomp; i++) { comps[nc][i] = comp[i]; cid[comp[i]] = nc; }
            csize[nc++] = ncomp;
        }
    }
    printf("Strong components (Kosaraju-Sharir)\n%d components, found sink-first:\n", nc);
    for (int c = 0; c < nc; c++) {
        printf("  C%d: [", c);
        for (int i = 0; i < csize[c]; i++) printf(i ? ", %d" : "%d", comps[c][i]);
        printf("]\n");
    }
    printf("root label of each vertex: [");
    for (int v = 0; v < N; v++) printf(v ? ", %d" : "%d", root[v]);
    printf("]\ncondensation DAG edges: ");
    int dag[N][N] = {{0}}, first = 1;
    for (int i = 0; i < E; i++) if (cid[EDGES[i][0]] != cid[EDGES[i][1]]) dag[cid[EDGES[i][0]]][cid[EDGES[i][1]]] = 1;
    for (int a = 0; a < nc; a++)
        for (int b = 0; b < nc; b++)
            if (dag[a][b]) { printf(first ? "C%d->C%d" : ", C%d->C%d", a, b); first = 0; }
    printf("\n");
    return 0;
}

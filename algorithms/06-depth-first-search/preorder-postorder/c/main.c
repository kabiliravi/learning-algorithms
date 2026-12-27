/* Depth-first search: preorder, postorder, clock times and edge classification
 * (Erickson, Algorithms, Section 6.1).
 * Usage: gcc -O2 -o main main.c && ./main  -- runs DFSALL on a built-in directed graph. */
#include <stdio.h>

#define N 8
#define E 12
static const int EDGES[E][2] = {{0, 1}, {0, 2}, {0, 4}, {0, 5}, {1, 3}, {2, 3}, {2, 6}, {3, 4}, {4, 1}, {5, 6}, {6, 7}, {7, 5}};
static int adj[N][N], deg[N], pre[N], post[N], parent[N], preorder[N], postorder[N], npre, npost, clock_;

static void dfs(int v) {
    pre[v] = ++clock_; /* v becomes active */
    preorder[npre++] = v;
    for (int k = 0; k < deg[v]; k++) {
        int w = adj[v][k];
        if (pre[w] == 0) { parent[w] = v; dfs(w); }
    }
    post[v] = ++clock_; /* v is finished */
    postorder[npost++] = v;
}

static void print_array(const char *label, const int *a) {
    printf("%s[", label);
    for (int i = 0; i < N; i++) printf(i ? ", %d" : "%d", a[i]);
    printf("]\n");
}

int main(void) {
    for (int i = 0; i < E; i++) adj[EDGES[i][0]][deg[EDGES[i][0]]++] = EDGES[i][1];
    for (int v = 0; v < N; v++) parent[v] = -1;
    for (int v = 0; v < N; v++) if (pre[v] == 0) dfs(v); /* DFSALL */
    printf("DFS of a directed graph with V=%d, E=%d\n", N, E);
    for (int v = 0; v < N; v++) printf("  vertex %d: [pre %2d, post %2d] parent %d\n", v, pre[v], post[v], parent[v]);
    print_array("preorder  ", preorder);
    print_array("postorder ", postorder);
    for (int i = 0; i < E; i++) { /* compare the active intervals [pre, post] */
        int u = EDGES[i][0], v = EDGES[i][1];
        const char *kind = "cross";
        if (parent[v] == u) kind = "tree";
        else if (pre[u] < pre[v] && post[v] < post[u]) kind = "forward";
        else if (pre[v] <= pre[u] && post[u] <= post[v]) kind = "back";
        printf("  edge %d->%d: %s\n", u, v, kind);
    }
    return 0;
}

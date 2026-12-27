/* Strong components in one depth-first search: Tarjan's algorithm with low values
 * (Erickson, Algorithms, Section 6.6).
 * Usage: gcc -O2 -o main main.c && ./main  -- runs on a built-in directed graph. */
#include <stdio.h>
#include <stdlib.h>

#define N 8
#define E 10
static const int EDGES[E][2] = {{0, 1}, {1, 2}, {2, 0}, {2, 3}, {3, 4}, {4, 5}, {5, 3}, {6, 5}, {6, 7}, {7, 6}};
static int adj[N][N], deg[N], pre[N], low[N], on_stack[N], stack_[N], top, clock_;
static int comps[N][N], csize[N], nc;

static int cmp(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }
static int min(int a, int b) { return a < b ? a : b; }

static void dfs(int v) {
    pre[v] = low[v] = ++clock_;
    stack_[top++] = v;
    on_stack[v] = 1;
    for (int k = 0; k < deg[v]; k++) {
        int w = adj[v][k];
        if (pre[w] == 0) { dfs(w); low[v] = min(low[v], low[w]); }
        else if (on_stack[w]) low[v] = min(low[v], pre[w]); /* w's component is not finished yet */
    }
    if (low[v] == pre[v]) { /* v is the root of a strong component */
        int w;
        csize[nc] = 0;
        do { w = stack_[--top]; on_stack[w] = 0; comps[nc][csize[nc]++] = w; } while (w != v);
        qsort(comps[nc], csize[nc], sizeof(int), cmp);
        nc++;
    }
}

static void print_array(const char *label, const int *a, int n) {
    printf("%s[", label);
    for (int i = 0; i < n; i++) printf(i ? ", %d" : "%d", a[i]);
    printf("]\n");
}

int main(void) {
    for (int i = 0; i < E; i++) adj[EDGES[i][0]][deg[EDGES[i][0]]++] = EDGES[i][1];
    for (int v = 0; v < N; v++) if (pre[v] == 0) dfs(v);
    printf("Strong components (Tarjan)\n");
    print_array("pre ", pre, N);
    print_array("low ", low, N);
    printf("%d components, found sink-first:\n", nc);
    for (int c = 0; c < nc; c++) { printf("  C%d: ", c); print_array("", comps[c], csize[c]); }
    return 0;
}

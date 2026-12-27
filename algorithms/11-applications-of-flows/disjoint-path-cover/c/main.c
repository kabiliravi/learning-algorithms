/* Minimum disjoint path cover of a DAG via bipartite matching (Erickson, Algorithms, Section 11.5).
 * Usage: gcc -O2 -o main main.c && ./main  -- covers a built-in DAG with as few vertex-disjoint paths as possible.
 * Split every vertex into v_out (left) and v_in (right); #paths = V - |max matching|. */
#include <stdio.h>

#define MAXN 40

/* Edmonds-Karp on an n x n capacity matrix; cap becomes the residual matrix. */
static int max_flow(int n, int cap[MAXN][MAXN], int s, int t) {
    int total = 0;
    for (;;) {
        int parent[MAXN], queue[MAXN], head = 0, tail = 0;
        for (int v = 0; v < n; v++) parent[v] = -1;
        parent[s] = s;
        queue[tail++] = s;
        while (head < tail) {
            int u = queue[head++];
            for (int v = 0; v < n; v++) if (cap[u][v] > 0 && parent[v] == -1) { parent[v] = u; queue[tail++] = v; }
        }
        if (parent[t] == -1) return total;
        int b = 1 << 30;
        for (int v = t; v != s; v = parent[v]) if (cap[parent[v]][v] < b) b = cap[parent[v]][v];
        for (int v = t; v != s; v = parent[v]) { cap[parent[v]][v] -= b; cap[v][parent[v]] += b; }
        total += b;
    }
}

/* Vertices reachable from s in the residual graph (the source side of a minimum cut). */
static void reachable(int n, int cap[MAXN][MAXN], int s, int reach[MAXN]) {
    int stack[MAXN], top = 0;
    for (int v = 0; v < n; v++) reach[v] = 0;
    reach[s] = 1;
    stack[top++] = s;
    while (top > 0) {
        int u = stack[--top];
        for (int v = 0; v < n; v++) if (cap[u][v] > 0 && !reach[v]) { reach[v] = 1; stack[top++] = v; }
    }
}

/* Follows one unit of flow from "from" to "to", consuming it; returns the number of vertices. */
static int walk(int flow[MAXN][MAXN], int from, int to, int path[MAXN]) {
    int m = 0, u = from;
    path[m++] = from;
    while (u != to) {
        int v = 0;
        while (flow[u][v] <= 0) v++;
        flow[u][v]--;
        path[m++] = v;
        u = v;
    }
    return m;
}

static void print_path(const char *prefix, const int *path, int m) {
    printf("%s", prefix);
    for (int i = 0; i < m; i++) printf(i ? " -> %d" : "%d", path[i]);
    printf("\n");
}

#define N 8
#define E 10
static const int EDGES[E][2] = {{0, 1}, {0, 2}, {1, 3}, {2, 3}, {3, 4}, {2, 5}, {5, 6}, {4, 7}, {6, 7}, {1, 5}};
static int cap[MAXN][MAXN];

int main(void) {
    int n = 2 * N + 2, s = 2 * N, t = 2 * N + 1; /* v_out = v, v_in = N + v */
    for (int v = 0; v < N; v++) { cap[s][v] = 1; cap[N + v][t] = 1; }
    for (int i = 0; i < E; i++) cap[EDGES[i][0]][N + EDGES[i][1]] = 1;
    int m = max_flow(n, cap, s, t);
    int succ[N], has_pred[N] = {0};
    for (int v = 0; v < N; v++) succ[v] = -1;
    for (int i = 0; i < E; i++)
        if (cap[EDGES[i][0]][N + EDGES[i][1]] == 0) { succ[EDGES[i][0]] = EDGES[i][1]; has_pred[EDGES[i][1]] = 1; } /* matched */
    printf("Disjoint path cover of a DAG with V=%d, E=%d\n", N, E);
    printf("maximum matching = %d, so minimum number of paths = V - %d = %d\n", m, m, N - m);
    for (int v = 0; v < N; v++) {
        if (has_pred[v]) continue;
        int path[N], len = 0;
        for (int x = v; x != -1; x = succ[x]) path[len++] = x;
        print_path("  ", path, len);
    }
    (void)reachable;
    (void)walk;
    return 0;
}

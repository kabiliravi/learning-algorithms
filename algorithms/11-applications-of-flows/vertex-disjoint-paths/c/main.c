/* Vertex-disjoint paths by splitting every vertex into v_in -> v_out with capacity 1
 * (Erickson, Algorithms, Section 11.2).
 * Usage: gcc -O2 -o main main.c && ./main  -- compares edge-disjoint and vertex-disjoint s->t paths. */
#include <stdio.h>
#include <string.h>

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
#define S 0
#define T 7
#define E 11
static const int EDGES[E][2] = {{0, 1}, {0, 2}, {0, 3}, {1, 4}, {2, 4}, {3, 5}, {4, 5}, {4, 6}, {5, 7}, {6, 7}, {4, 7}};
static int cap[MAXN][MAXN], flow[MAXN][MAXN];

int main(void) {
    for (int i = 0; i < E; i++) cap[EDGES[i][0]][EDGES[i][1]] = 1;
    int edge_k = max_flow(N, cap, S, T);
    /* Split: v_in = v, v_out = v + N. Edge u->v becomes u_out -> v_in; s and t are not limited. */
    memset(cap, 0, sizeof cap);
    for (int v = 0; v < N; v++) cap[v][v + N] = (v == S || v == T) ? E + 1 : 1;
    for (int i = 0; i < E; i++) cap[EDGES[i][0] + N][EDGES[i][1]] = 1;
    int vert_k = max_flow(2 * N, cap, S, T + N);
    printf("Disjoint paths from %d to %d (V=%d, E=%d)\n", S, T, N, E);
    printf("edge-disjoint paths:   %d\n", edge_k);
    printf("vertex-disjoint paths: %d (split graph has %d vertices)\n", vert_k, 2 * N);
    for (int i = 0; i < E; i++) flow[EDGES[i][0]][EDGES[i][1]] = cap[EDGES[i][0] + N][EDGES[i][1]] == 0; /* used iff residual 0 */
    int path[MAXN];
    for (int i = 0; i < vert_k; i++) print_path("  ", path, walk(flow, S, T, path));
    (void)reachable;
    return 0;
}

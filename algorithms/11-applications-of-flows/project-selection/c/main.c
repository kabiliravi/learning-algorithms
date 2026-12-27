/* Project selection (maximum-weight closure) via minimum cut (Erickson, Algorithms, Section 11.7).
 * Usage: gcc -O2 -o main main.c && ./main  -- picks the most profitable set of projects closed under prerequisites.
 * Network: s -> p (profit) if profit > 0, p -> t (cost) if profit < 0, i -> j (inf) if i needs j. */
#include <stdio.h>
#include <stdlib.h>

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

#define K 8
#define D 6
static const char *NAMES[K] = {"app", "website", "servers", "design", "database", "api", "ads", "license"};
static const int PROFIT[K] = {8, 6, -4, -3, -5, 2, 1, -3};
static const int NEEDS[D][2] = {{0, 2}, {0, 3}, {1, 3}, {1, 4}, {5, 4}, {6, 7}}; /* (i, j): doing i requires doing j */
static int cap[MAXN][MAXN];

int main(void) {
    int s = K, t = K + 1, n = K + 2, big = 1, positive = 0;
    for (int i = 0; i < K; i++) {
        big += abs(PROFIT[i]);
        if (PROFIT[i] > 0) { cap[s][i] = PROFIT[i]; positive += PROFIT[i]; }
        else if (PROFIT[i] < 0) cap[i][t] = -PROFIT[i];
    }
    for (int d = 0; d < D; d++) cap[NEEDS[d][0]][NEEDS[d][1]] = big;
    int cut = max_flow(n, cap, s, t);
    int reach[MAXN], total = 0, any = 0;
    reachable(n, cap, s, reach);
    printf("Project selection\n  ");
    for (int i = 0; i < K; i++) printf(i ? ", %s(%+d)" : "%s(%+d)", NAMES[i], PROFIT[i]);
    printf("\n  prerequisites: ");
    for (int d = 0; d < D; d++) printf(d ? ", %s needs %s" : "%s needs %s", NAMES[NEEDS[d][0]], NAMES[NEEDS[d][1]]);
    printf("\npositive profit %d - min cut %d = best profit %d\n", positive, cut, positive - cut);
    printf("chosen projects: ");
    for (int i = 0; i < K; i++) if (reach[i]) { printf(any ? ", %s" : "%s", NAMES[i]); any = 1; total += PROFIT[i]; }
    printf("%s (profit %d)\n", any ? "" : "none", total);
    (void)walk;
    (void)print_path;
    return 0;
}

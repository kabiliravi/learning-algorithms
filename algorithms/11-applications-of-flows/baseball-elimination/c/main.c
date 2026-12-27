/* Baseball elimination via maximum flow (Erickson, Algorithms, Section 11.6).
 * Usage: gcc -O2 -o main main.c && ./main  -- tests every team of a built-in division for elimination.
 * Network: s -> game{i,j} (g_ij) -> i, j (inf); team i -> t (W[x] + R[x] - W[i]). */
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

#define K 5
static const char *TEAMS[K] = {"NewYork", "Baltimore", "Boston", "Toronto", "Detroit"};
static const int WINS[K] = {75, 71, 69, 63, 49}, LEFT[K] = {28, 28, 27, 27, 27};
static const int GAMES[K][K] = {{0, 3, 8, 7, 3}, {3, 0, 2, 7, 7}, {8, 2, 0, 0, 3}, {7, 7, 0, 0, 3}, {3, 7, 3, 3, 0}};
static int cap[MAXN][MAXN];

static void check(int x) {
    int best = WINS[x] + LEFT[x];
    for (int i = 0; i < K; i++)
        if (WINS[i] > best) { printf("  %-9s eliminated trivially: %s already has %d > %d wins\n", TEAMS[x], TEAMS[i], WINS[i], best); return; }
    int pi[K * K], pj[K * K], np = 0, big = 1, needed = 0;
    for (int i = 0; i < K; i++)
        for (int j = i + 1; j < K; j++)
            if (i != x && j != x && GAMES[i][j] > 0) { pi[np] = i; pj[np] = j; np++; }
    for (int i = 0; i < K; i++) big += LEFT[i];
    int n = 2 + np + K, s = 0, t = n - 1, base = 1 + np;
    memset(cap, 0, sizeof cap);
    for (int g = 0; g < np; g++) {
        cap[s][1 + g] = GAMES[pi[g]][pj[g]];
        cap[1 + g][base + pi[g]] = big;
        cap[1 + g][base + pj[g]] = big;
        needed += GAMES[pi[g]][pj[g]];
    }
    for (int i = 0; i < K; i++) if (i != x) cap[base + i][t] = best - WINS[i];
    int flow = max_flow(n, cap, s, t);
    if (flow == needed) { printf("  %-9s can still win (max %d wins; all %d other games fit)\n", TEAMS[x], best, needed); return; }
    int reach[MAXN], w = 0, g = 0, size = 0;
    reachable(n, cap, s, reach); /* certificate: teams on the source side of the minimum cut */
    printf("  %-9s eliminated (max %d wins; flow %d < %d games)\n", TEAMS[x], best, flow, needed);
    printf("            certificate {");
    for (int i = 0; i < K; i++) {
        if (i == x || !reach[base + i]) continue;
        printf(size ? ", %s" : "%s", TEAMS[i]);
        size++;
        w += WINS[i];
        for (int j = i + 1; j < K; j++) if (j != x && reach[base + j]) g += GAMES[i][j];
    }
    printf("}: %d wins + %d games = %d > %d x %d = %d\n", w, g, w + g, size, best, size * best);
}

int main(void) {
    printf("Baseball elimination\n");
    for (int x = 0; x < K; x++) check(x);
    (void)walk;
    (void)print_path;
    return 0;
}

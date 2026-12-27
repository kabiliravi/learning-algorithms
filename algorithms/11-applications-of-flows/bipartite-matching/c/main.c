/* Maximum bipartite matching via maximum flow (Erickson, Algorithms, Section 11.3).
 * Usage: gcc -O2 -o main main.c && ./main  -- matches workers to jobs they are qualified for.
 * Network: s -> each worker (cap 1), worker -> qualified job (cap 1), each job -> t (cap 1). */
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

#define NL 4
#define NR 4
#define Q 7
static const char *WORKERS[NL] = {"Ana", "Ben", "Cai", "Dee"};
static const char *JOBS[NR] = {"cook", "driver", "medic", "pilot"};
static const int CAN_DO[Q][2] = {{0, 0}, {0, 1}, {1, 0}, {2, 0}, {2, 1}, {3, 2}, {3, 3}};
static int cap[MAXN][MAXN];

static void print_names(const char **names, int count, const int *keep, int offset) {
    for (int i = 0, first = 1; i < count; i++)
        if (keep[offset + i]) { printf(first ? "%s" : ", %s", names[i]); first = 0; }
}

int main(void) {
    int n = NL + NR + 2, s = 0, t = n - 1; /* workers are 1..NL, jobs are NL+1..NL+NR */
    for (int i = 0; i < NL; i++) cap[s][1 + i] = 1;
    for (int j = 0; j < NR; j++) cap[1 + NL + j][t] = 1;
    for (int q = 0; q < Q; q++) cap[1 + CAN_DO[q][0]][1 + NL + CAN_DO[q][1]] = 1;
    int size = max_flow(n, cap, s, t);
    printf("Bipartite matching: %d workers, %d jobs, %d qualifications\n", NL, NR, Q);
    printf("maximum matching size = %d\n", size);
    for (int q = 0; q < Q; q++)
        if (cap[1 + CAN_DO[q][0]][1 + NL + CAN_DO[q][1]] == 0) printf("  %s -> %s\n", WORKERS[CAN_DO[q][0]], JOBS[CAN_DO[q][1]]);
    int unmatched[MAXN] = {0}, any = 0;
    for (int i = 0; i < NL; i++) if (cap[s][1 + i] == 1) { unmatched[i] = 1; any = 1; }
    printf("unmatched workers: ");
    if (any) print_names(WORKERS, NL, unmatched, 0); else printf("none");
    printf("\n");
    /* Certificate from the minimum cut: reachable workers A have neighborhood N(A) = reachable jobs. */
    int reach[MAXN], a = 0, na = 0;
    reachable(n, cap, s, reach);
    for (int i = 0; i < NL; i++) a += reach[1 + i];
    for (int j = 0; j < NR; j++) na += reach[1 + NL + j];
    if (a > na) {
        printf("Hall violation: {");
        print_names(WORKERS, NL, reach, 1);
        printf("} can only do {");
        print_names(JOBS, NR, reach, 1 + NL);
        printf("}, so no perfect matching exists\n");
    } else {
        printf("the matching is perfect\n");
    }
    (void)walk;
    (void)print_path;
    return 0;
}

/* Flow decomposition: every (s,t)-flow is a sum of at most E path flows and cycle flows
 * (Erickson, Algorithms, Section 10.5).
 * Usage: gcc -O2 -o main main.c && ./main  -- decomposes a built-in feasible flow (s = 0, t = 5) that contains a cycle. */
#include <stdio.h>

#define N 6
#define E 9
#define S 0
#define T 5
static const int FLOW[E][3] = {{0, 1, 5}, {0, 2, 3}, {1, 2, 1}, {1, 3, 4}, {2, 4, 6}, {3, 2, 2}, {3, 5, 6}, {4, 3, 4}, {4, 5, 2}};
static int f[N][N];

static int out(int v) {
    int s = 0;
    for (int w = 0; w < N; w++) s += f[v][w];
    return s;
}

int main(void) {
    for (int i = 0; i < E; i++) f[FLOW[i][0]][FLOW[i][1]] = FLOW[i][2];
    printf("Decomposing a flow of value %d on %d edges (s=%d, t=%d)\n", out(S), E, S, T);
    int pieces = 0;
    for (;;) {
        int start = S;
        if (out(S) == 0) {
            start = -1;
            for (int v = 0; v < N && start == -1; v++) if (out(v) > 0) start = v;
            if (start == -1) break;
        }
        int walk[N + 1], m = 0, pos[N], lo = 0;
        const char *kind = NULL;
        for (int v = 0; v < N; v++) pos[v] = -1;
        walk[m++] = start;
        pos[start] = 0;
        while (kind == NULL) {
            int u = walk[m - 1];
            if (u == T && start == S) { kind = "path"; break; }
            int v = 0;
            while (f[u][v] == 0) v++; /* follow any edge that carries flow */
            if (pos[v] != -1) { lo = pos[v]; walk[m++] = v; kind = "cycle"; } /* closed a directed cycle */
            else { pos[v] = m; walk[m++] = v; }
        }
        int b = 1 << 30;
        for (int i = lo; i + 1 < m; i++) if (f[walk[i]][walk[i + 1]] < b) b = f[walk[i]][walk[i + 1]];
        for (int i = lo; i + 1 < m; i++) f[walk[i]][walk[i + 1]] -= b;
        pieces++;
        printf("  %-5s ", kind);
        for (int i = lo; i < m; i++) printf(i > lo ? " -> %d" : "%d", walk[i]);
        printf(" carries %d\n", b);
    }
    printf("%d pieces (at most E = %d); each removal zeroes at least one edge\n", pieces, E);
    return 0;
}

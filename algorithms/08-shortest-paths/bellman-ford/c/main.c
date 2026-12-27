/* Bellman-Ford shortest paths with negative edges and negative-cycle detection
 * (Erickson, Algorithms, Section 8.7).
 * Usage: gcc -O2 -o main main.c && ./main  -- runs on two built-in graphs (source 0).
 * Each pass relaxes every tense edge (in input order); after i passes dist(v) is at most the
 * length of the shortest walk to v with at most i edges. V-1 passes suffice unless a negative
 * cycle is reachable, in which case some edge is still tense afterward. */
#include <stdio.h>

#define N 5
#define E 10
static int dist[N], finite[N], pred[N], pred_w[N];

static void show(void) {
    printf("[");
    for (int i = 0; i < N; i++) {
        if (i) printf(", ");
        if (finite[i]) printf("%d", dist[i]); else printf("inf");
    }
    printf("]");
}

static int tense(int u, int v, int w) { return finite[u] && (!finite[v] || dist[u] + w < dist[v]); }

static void bellman_ford(const char *name, const int edges[E][3], int s) {
    printf("%s: V=%d, E=%d, source %d\n", name, N, E, s);
    for (int v = 0; v < N; v++) { finite[v] = 0; pred[v] = -1; pred_w[v] = 0; }
    dist[s] = 0;
    finite[s] = 1;
    for (int i = 1; i < N; i++) {
        int changed = 0;
        for (int k = 0; k < E; k++) {
            int u = edges[k][0], v = edges[k][1], w = edges[k][2];
            if (tense(u, v, w)) { dist[v] = dist[u] + w; finite[v] = 1; pred[v] = u; pred_w[v] = w; changed = 1; }
        }
        printf("  pass %d: ", i);
        show();
        printf("\n");
        if (!changed) { printf("  no tense edges left; stopping early\n"); break; }
    }
    for (int k = 0; k < E; k++) { /* one more pass: anything still tense? */
        int u = edges[k][0], v = edges[k][1], w = edges[k][2];
        if (!tense(u, v, w)) continue;
        pred[v] = u;
        pred_w[v] = w;
        int x = v;
        for (int j = 0; j < N; j++) x = pred[x]; /* walk back V times to land on the cycle */
        int cycle[N + 1], m = 0, length = pred_w[x];
        cycle[m++] = x;
        for (int y = pred[x]; y != x; y = pred[y]) { cycle[m++] = y; length += pred_w[y]; }
        cycle[m++] = x;
        printf("  edge %d->%d still tense: negative cycle ", u, v);
        for (int j = m - 1; j >= 0; j--) printf(j == m - 1 ? "%d" : " -> %d", cycle[j]);
        printf(" (length %d)\n", length);
        return;
    }
    printf("  shortest distances ");
    show();
    printf(", predecessors [");
    for (int v = 0; v < N; v++) printf(v ? ", %d" : "%d", pred[v]);
    printf("]\n");
}

int main(void) {
    const int good[E][3] = {{0, 1, 6}, {0, 2, 7}, {1, 2, 8}, {1, 3, 5}, {1, 4, -4}, {2, 3, -3}, {2, 4, 9}, {3, 1, -2}, {4, 0, 2}, {4, 3, 7}};
    const int bad[E][3] = {{0, 1, 6}, {0, 2, 7}, {1, 2, 8}, {1, 3, 5}, {1, 4, -4}, {2, 3, -3}, {2, 4, 9}, {3, 1, -2}, {4, 0, 2}, {4, 3, 1}};
    bellman_ford("graph A", good, 0);
    bellman_ford("graph B", bad, 0);
    return 0;
}

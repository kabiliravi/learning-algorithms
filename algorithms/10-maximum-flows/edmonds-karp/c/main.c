/* Edmonds-Karp maximum flow: always augment along a shortest (fewest-edges) residual path,
 * found by breadth-first search (Erickson, Algorithms, Section 10.6).
 * Usage: gcc -O2 -o main main.c && ./main  -- runs on a built-in flow network, s = 0, t = 5.
 * At most O(VE) augmentations, so O(VE^2) time overall, independent of the capacities. */
#include <stdio.h>

#define N 6
#define E 10
#define S 0
#define T 5
static const int EDGES[E][3] = {{0, 1, 16}, {0, 2, 13}, {1, 2, 10}, {2, 1, 4}, {1, 3, 12}, {3, 2, 9}, {2, 4, 14}, {4, 3, 7}, {3, 5, 20}, {4, 5, 4}};
static int res[N][N];

static int bfs_path(int path[N]) { /* returns the number of vertices on the path, 0 if none */
    int parent[N], queue[N], head = 0, tail = 0;
    for (int v = 0; v < N; v++) parent[v] = -1;
    parent[S] = S;
    queue[tail++] = S;
    while (head < tail) {
        int u = queue[head++];
        for (int v = 0; v < N; v++) if (res[u][v] > 0 && parent[v] == -1) { parent[v] = u; queue[tail++] = v; }
    }
    if (parent[T] == -1) return 0;
    int rev[N], m = 0;
    for (int x = T;; x = parent[x]) { rev[m++] = x; if (x == S) break; }
    for (int i = 0; i < m; i++) path[i] = rev[m - 1 - i];
    return m;
}

int main(void) {
    for (int i = 0; i < E; i++) res[EDGES[i][0]][EDGES[i][1]] += EDGES[i][2];
    printf("Edmonds-Karp on V=%d, E=%d, s=%d, t=%d\n", N, E, S, T);
    int total = 0, rounds = 0, path[N], m;
    while ((m = bfs_path(path)) > 0) {
        int b = 1 << 30;
        for (int i = 0; i + 1 < m; i++) if (res[path[i]][path[i + 1]] < b) b = res[path[i]][path[i + 1]];
        for (int i = 0; i + 1 < m; i++) { res[path[i]][path[i + 1]] -= b; res[path[i + 1]][path[i]] += b; }
        total += b;
        rounds++;
        printf("  augmentation %d: ", rounds);
        for (int i = 0; i < m; i++) printf(i ? " -> %d" : "%d", path[i]);
        printf(" (%d edges) by %d\n", m - 1, b);
    }
    printf("maximum flow value %d after %d augmentations\nedge flows: ", total, rounds);
    for (int i = 0; i < E; i++) {
        int c = EDGES[i][2], f = c - res[EDGES[i][0]][EDGES[i][1]];
        if (f < 0) f = 0;
        if (f > c) f = c;
        printf(i ? ", %d->%d:%d/%d" : "%d->%d:%d/%d", EDGES[i][0], EDGES[i][1], f, c);
    }
    printf("\n");
    return 0;
}

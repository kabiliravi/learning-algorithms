/* All-pairs shortest paths by min-plus ("funny") matrix multiplication with repeated squaring
 * (Erickson, Algorithms, Sections 9.6-9.7).
 * Usage: gcc -O2 -o main main.c && ./main  -- runs on a built-in directed graph with negative edges.
 * D_l[u][v] = shortest walk u ~> v with at most l edges; D_{2l} = D_l (min,+) D_l. */
#include <stdio.h>
#include <string.h>

#define N 5
#define E 10
#define INF (1LL << 40)
static const int EDGES[E][3] = {{0, 1, 6}, {0, 2, 7}, {1, 2, 8}, {1, 3, 5}, {1, 4, -4}, {2, 3, -3}, {2, 4, 9}, {3, 1, -2}, {4, 0, 2}, {4, 3, 7}};

static void show(long long d[N][N]) {
    printf("       ");
    for (int v = 0; v < N; v++) printf("%5d", v);
    printf("\n");
    for (int u = 0; u < N; u++) {
        printf("  %3d: ", u);
        for (int v = 0; v < N; v++) {
            if (d[u][v] >= INF / 2) printf("%5s", "inf"); else printf("%5lld", d[u][v]);
        }
        printf("\n");
    }
}

/* c = a (min,+) b: c[u][v] = min over x of a[u][x] + b[x][v] */
static void funny_multiply(long long a[N][N], long long b[N][N], long long c[N][N]) {
    for (int u = 0; u < N; u++)
        for (int v = 0; v < N; v++) {
            c[u][v] = INF;
            for (int x = 0; x < N; x++)
                if (a[u][x] < INF / 2 && b[x][v] < INF / 2 && a[u][x] + b[x][v] < c[u][v]) c[u][v] = a[u][x] + b[x][v];
        }
}

int main(void) {
    long long d[N][N], t[N][N];
    for (int u = 0; u < N; u++) for (int v = 0; v < N; v++) d[u][v] = u == v ? 0 : INF;
    for (int i = 0; i < E; i++) d[EDGES[i][0]][EDGES[i][1]] = EDGES[i][2];
    printf("Min-plus repeated squaring on V=%d, E=%d\n", N, E);
    printf("D_1 (at most 1 edge):\n");
    show(d);
    int len = 1;
    while (len < N - 1) {
        funny_multiply(d, d, t);
        memcpy(d, t, sizeof d);
        len *= 2;
        printf("D_%d (at most %d edges):\n", len, len);
        show(d);
    }
    printf("%d >= V-1 = %d, so D_%d holds the shortest-path distances\n", len, N - 1, len);
    return 0;
}

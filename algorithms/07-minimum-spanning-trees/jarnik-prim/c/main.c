/* Jarnik's (Prim's) minimum spanning tree algorithm (Erickson, Algorithms, Section 7.4).
 * Usage: gcc -O2 -o main main.c && ./main [S]  -- start vertex S (default 0).
 * Grows one tree from S, always adding the lightest edge with exactly one endpoint in the tree.
 * The priority queue is a linear scan over vertices; ties are broken by edge index. */
#include <stdio.h>
#include <stdlib.h>

#define N 7
#define E 10
static const int EDGES[E][3] = {{0, 1, 4}, {0, 2, 1}, {1, 2, 2}, {1, 3, 5}, {2, 3, 8}, {2, 4, 10}, {3, 4, 2}, {3, 5, 6}, {4, 5, 3}, {5, 6, 1}};

static int less(int i, int j) { return EDGES[i][2] < EDGES[j][2] || (EDGES[i][2] == EDGES[j][2] && i < j); }

int main(int argc, char **argv) {
    int s = argc > 1 ? atoi(argv[1]) : 0;
    int in_tree[N] = {0}, best[N], total = 0; /* best[v]: lightest edge tree->v */
    for (int v = 0; v < N; v++) best[v] = -1;
    in_tree[s] = 1;
    for (int i = 0; i < E; i++) {
        if (EDGES[i][0] == s && best[EDGES[i][1]] == -1) best[EDGES[i][1]] = i;
        if (EDGES[i][1] == s && best[EDGES[i][0]] == -1) best[EDGES[i][0]] = i;
    }
    printf("Jarnik/Prim from vertex %d\n", s);
    for (int step = 0; step < N - 1; step++) {
        int v = -1;
        for (int x = 0; x < N; x++) /* extract-min */
            if (!in_tree[x] && best[x] != -1 && (v == -1 || less(best[x], best[v]))) v = x;
        if (v == -1) break; /* graph is disconnected */
        const int *e = EDGES[best[v]];
        in_tree[v] = 1;
        total += e[2];
        printf("  add (%d,%d) w=%d -> vertex %d joins the tree\n", e[0], e[1], e[2], v);
        for (int i = 0; i < E; i++) { /* decrease-key over edges incident to v */
            int x = EDGES[i][0] == v ? EDGES[i][1] : EDGES[i][1] == v ? EDGES[i][0] : -1;
            if (x >= 0 && !in_tree[x] && (best[x] == -1 || less(i, best[x]))) best[x] = i;
        }
    }
    printf("MST total weight %d\n", total);
    return 0;
}

/* Counting and labeling connected components with whatever-first search over all vertices
 * (Erickson, Algorithms, Section 5.6 "Disconnected Graphs").
 * Usage: gcc -O2 -o main main.c && ./main  -- runs on a built-in graph with three components. */
#include <stdio.h>

#define N 11
#define E 10

int main(void) {
    int edges[E][2] = {{0, 1}, {0, 2}, {1, 3}, {2, 3}, {3, 4}, {4, 5}, {5, 6}, {4, 6}, {7, 8}, {8, 9}};
    int adj[N][N], deg[N] = {0}, comp[N], count = 0;
    for (int i = 0; i < E; i++) {
        int u = edges[i][0], v = edges[i][1];
        adj[u][deg[u]++] = v;
        adj[v][deg[v]++] = u;
    }
    for (int v = 0; v < N; v++) comp[v] = -1;
    for (int v = 0; v < N; v++) { /* WFSALL: start a new search at each unmarked vertex */
        if (comp[v] != -1) continue;
        int stack[2 * E + 1], top = 0;
        stack[top++] = v;
        while (top > 0) {
            int u = stack[--top];
            if (comp[u] == -1) {
                comp[u] = count;
                for (int k = 0; k < deg[u]; k++) if (comp[adj[u][k]] == -1) stack[top++] = adj[u][k];
            }
        }
        count++;
    }
    printf("Connected components of a graph with V=%d, E=%d\nnumber of components: %d\n", N, E, count);
    printf("component label of each vertex: [");
    for (int v = 0; v < N; v++) printf(v ? ", %d" : "%d", comp[v]);
    printf("]\n");
    for (int c = 0; c < count; c++) {
        int first = 1;
        printf("  component %d: [", c);
        for (int v = 0; v < N; v++) if (comp[v] == c) { printf(first ? "%d" : ", %d", v); first = 0; }
        printf("]\n");
    }
    int q[3][2] = {{0, 6}, {2, 8}, {10, 10}};
    for (int i = 0; i < 3; i++) printf("connected(%d, %d)? %s\n", q[i][0], q[i][1], comp[q[i][0]] == comp[q[i][1]] ? "yes" : "no");
    return 0;
}

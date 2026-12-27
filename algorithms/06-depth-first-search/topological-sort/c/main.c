/* Topological sort of a DAG by reversing the DFS postorder (Erickson, Algorithms, Section 6.3).
 * Usage: gcc -O2 -o main main.c && ./main  -- sorts a built-in DAG of tasks with dependencies. */
#include <stdio.h>

#define N 8
#define E 10
static const char *TASKS[N] = {"shop", "chop", "boil", "mix", "serve", "bake", "preheat", "grease"};
static const int EDGES[E][2] = {{0, 1}, {0, 2}, {1, 3}, {2, 3}, {3, 4}, {2, 5}, {5, 4}, {6, 5}, {6, 7}, {7, 4}};
static int adj[N][N], deg[N], seen[N], postorder[N], npost;

static void dfs(int v) {
    seen[v] = 1;
    for (int k = 0; k < deg[v]; k++) if (!seen[adj[v][k]]) dfs(adj[v][k]);
    postorder[npost++] = v; /* v finishes after everything it can reach */
}

int main(void) {
    for (int i = 0; i < E; i++) adj[EDGES[i][0]][deg[EDGES[i][0]]++] = EDGES[i][1];
    for (int v = 0; v < N; v++) if (!seen[v]) dfs(v);
    int order[N], position[N], ok = 1;
    for (int i = 0; i < N; i++) { order[i] = postorder[N - 1 - i]; position[order[i]] = i; } /* reverse postorder */
    printf("Topological sort (reverse postorder)\nedges: ");
    for (int i = 0; i < E; i++) {
        printf(i ? ", %s->%s" : "%s->%s", TASKS[EDGES[i][0]], TASKS[EDGES[i][1]]);
        if (position[EDGES[i][0]] >= position[EDGES[i][1]]) ok = 0;
    }
    printf("\norder (vertex ids): [");
    for (int i = 0; i < N; i++) printf(i ? ", %d" : "%d", order[i]);
    printf("]\norder (names):");
    for (int i = 0; i < N; i++) printf(" %s", TASKS[order[i]]);
    printf("\nevery edge points forward: %s\n", ok ? "yes" : "no");
    return 0;
}

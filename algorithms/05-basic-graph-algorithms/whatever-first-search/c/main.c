/* Whatever-first search with three kinds of bag: stack (depth-first-ish), queue
 * (breadth-first) and priority queue (best-first) (Erickson, Algorithms, Sections 5.5-5.6).
 * Usage: gcc -O2 -o main main.c && ./main [S]  -- start vertex (default 0). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 7
#define E 10
#define MAXBAG (2 * E + 2)
typedef struct { int p, v, w; } Item;

static int adjv[N][N], adjw[N][N], deg[N];

static void print_array(const int *a, int n) {
    printf("[");
    for (int i = 0; i < n; i++) printf(i ? ", %d" : "%d", a[i]);
    printf("]");
}

static int less(Item a, Item b) {
    if (a.w != b.w) return a.w < b.w;
    if (a.v != b.v) return a.v < b.v;
    return a.p < b.p;
}

/* Put (parent, vertex, weight) triples into the bag; mark a vertex when it is taken out. */
static void wfs(int s, const char *kind) {
    Item bag[MAXBAG];
    int head = 0, tail = 0; /* bag occupies bag[head..tail) */
    int marked[N] = {0}, parent[N], depth[N] = {0}, order[N], nord = 0, inserts = 1, tree_weight = 0;
    for (int i = 0; i < N; i++) parent[i] = -1;
    bag[tail++] = (Item){-1, s, 0};
    while (head < tail) {
        Item it;
        if (strcmp(kind, "stack") == 0) it = bag[--tail];
        else if (strcmp(kind, "queue") == 0) it = bag[head++];
        else {
            int k = head;
            for (int i = head + 1; i < tail; i++) if (less(bag[i], bag[k])) k = i;
            it = bag[k];
            memmove(bag + k, bag + k + 1, (tail - k - 1) * sizeof(Item));
            tail--;
        }
        if (!marked[it.v]) {
            marked[it.v] = 1;
            parent[it.v] = it.p;
            depth[it.v] = it.p >= 0 ? depth[it.p] + 1 : 0;
            tree_weight += it.w;
            order[nord++] = it.v;
            for (int k = 0; k < deg[it.v]; k++) { bag[tail++] = (Item){it.v, adjv[it.v][k], adjw[it.v][k]}; inserts++; }
        }
    }
    printf("%8s bag: visit order ", kind); print_array(order, nord);
    printf("\n          parents "); print_array(parent, N); printf(", %d bag insertions\n", inserts);
    if (strcmp(kind, "queue") == 0) { printf("          depths (fewest edges from %d) ", s); print_array(depth, N); printf("\n"); }
    if (strcmp(kind, "priority") == 0) printf("          tree weight %d (best-first by edge weight is Jarnik/Prim)\n", tree_weight);
}

int main(int argc, char **argv) {
    int s = argc > 1 ? atoi(argv[1]) : 0;
    int edges[E][3] = {{0, 1, 4}, {0, 2, 1}, {1, 2, 2}, {1, 3, 5}, {2, 3, 8}, {2, 4, 10}, {3, 4, 2}, {3, 5, 6}, {4, 5, 3}, {5, 6, 1}};
    for (int i = 0; i < E; i++) { /* edges are listed so that each adjacency list comes out sorted */
        int u = edges[i][0], v = edges[i][1], w = edges[i][2];
        adjv[u][deg[u]] = v; adjw[u][deg[u]++] = w;
        adjv[v][deg[v]] = u; adjw[v][deg[v]++] = w;
    }
    printf("Whatever-first search from %d (V=%d, E=%d)\n", s, N, E);
    wfs(s, "stack");
    wfs(s, "queue");
    wfs(s, "priority");
    return 0;
}

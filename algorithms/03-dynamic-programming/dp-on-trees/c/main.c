/* Dynamic programming on trees: maximum independent set in a rooted tree
 * (Erickson, Algorithms, Section 3.10).
 * Usage: gcc -O2 -o main main.c && ./main P0 P1 ...  -- parent of each vertex (-1 root; parent[v] < v). */
#include <stdio.h>
#include <stdlib.h>

#define MAXN 1024

static void run(const int *parent, int n) {
    int yes[MAXN], no[MAXN], taken[MAXN];
    for (int v = 0; v < n; v++) { yes[v] = 1; no[v] = 0; }
    /* Children have larger indices than parents, so scanning v downward finishes every
       child before its parent; each child adds its contribution to its parent. */
    for (int v = n - 1; v >= 1; v--) {
        int p = parent[v];
        yes[p] += no[v];
        no[p] += yes[v] > no[v] ? yes[v] : no[v];
    }
    printf("parents [");
    for (int v = 0; v < n; v++) printf(v ? ", %d" : "%d", parent[v]);
    printf("]: MIS size %d, vertices [", yes[0] > no[0] ? yes[0] : no[0]);
    int first = 1;
    for (int v = 0; v < n; v++) { /* reconstruct top-down */
        int parent_taken = v > 0 && taken[parent[v]];
        taken[v] = !parent_taken && yes[v] >= no[v];
        if (taken[v]) { printf(first ? "%d" : ", %d", v); first = 0; }
    }
    printf("]\n");
}

int main(int argc, char **argv) {
    printf("Maximum independent set in a tree\n");
    if (argc > 1) {
        int n = argc - 1 > MAXN ? MAXN : argc - 1, p[MAXN];
        for (int i = 0; i < n; i++) p[i] = atoi(argv[i + 1]);
        run(p, n);
        return 0;
    }
    int t1[] = {-1, 0, 0, 1, 1, 2, 2, 3, 3, 6}, t2[] = {-1, 0, 1, 2, 3, 4, 5}, t3[] = {-1, 0, 0, 0, 0, 0}, t4[] = {-1};
    int t5[] = {-1, 0, 0, 0, 1, 1, 2, 3, 3, 3, 4, 7, 7, 9};
    run(t1, 10); run(t2, 7); run(t3, 6); run(t4, 1); run(t5, 14);
    return 0;
}

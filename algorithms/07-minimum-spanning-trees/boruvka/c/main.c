/* Boruvka's minimum spanning tree algorithm (Erickson, Algorithms, Section 7.3).
 * Usage: gcc -O2 -o main main.c && ./main  -- runs on a built-in weighted undirected graph.
 * Each round, every component adds its lightest outgoing (safe) edge; the number of
 * components at least halves, so there are at most ceil(log2 V) rounds. Ties: edge index. */
#include <stdio.h>

#define N 7
#define E 10
static const int EDGES[E][3] = {{0, 1, 4}, {0, 2, 1}, {1, 2, 2}, {1, 3, 5}, {2, 3, 8}, {2, 4, 10}, {3, 4, 2}, {3, 5, 6}, {4, 5, 3}, {5, 6, 1}};
static int in_f[E], comp[N];

static int less(int i, int j) { return EDGES[i][2] < EDGES[j][2] || (EDGES[i][2] == EDGES[j][2] && i < j); }

static int label_components(void) { /* COUNTANDLABEL: whatever-first search over the forest F */
    int count = 0, stack[N], top;
    for (int v = 0; v < N; v++) comp[v] = -1;
    for (int s = 0; s < N; s++) {
        if (comp[s] != -1) continue;
        top = 0;
        stack[top++] = s;
        comp[s] = count;
        while (top > 0) {
            int v = stack[--top];
            for (int i = 0; i < E; i++) {
                if (!in_f[i]) continue;
                int w = EDGES[i][0] == v ? EDGES[i][1] : EDGES[i][1] == v ? EDGES[i][0] : -1;
                if (w >= 0 && comp[w] == -1) { comp[w] = count; stack[top++] = w; }
            }
        }
        count++;
    }
    return count;
}

int main(void) {
    int total = 0, rounds = 0;
    printf("Boruvka on V=%d, E=%d\n", N, E);
    for (;;) {
        int count = label_components();
        if (count == 1) break;
        rounds++;
        int safe[N]; /* lightest edge leaving each component */
        for (int c = 0; c < count; c++) safe[c] = -1;
        for (int i = 0; i < E; i++) {
            int cu = comp[EDGES[i][0]], cv = comp[EDGES[i][1]];
            if (cu == cv) continue;
            if (safe[cu] == -1 || less(i, safe[cu])) safe[cu] = i;
            if (safe[cv] == -1 || less(i, safe[cv])) safe[cv] = i;
        }
        printf("  round %d: %d components [", rounds, count);
        for (int v = 0; v < N; v++) printf(v ? ", %d" : "%d", comp[v]);
        printf("]\n    safe edges added: ");
        int first = 1;
        for (int c = 0; c < count; c++) {
            int i = safe[c];
            if (i != -1 && !in_f[i]) {
                in_f[i] = 1;
                total += EDGES[i][2];
                printf(first ? "(%d,%d) w=%d" : ", (%d,%d) w=%d", EDGES[i][0], EDGES[i][1], EDGES[i][2]);
                first = 0;
            }
        }
        printf("\n");
    }
    printf("MST total weight %d after %d rounds\n", total, rounds);
    return 0;
}

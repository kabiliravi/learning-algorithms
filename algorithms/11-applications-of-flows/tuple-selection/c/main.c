/* Tuple selection: exam scheduling with classes, rooms, time slots, and proctors as a
 * layered flow network (Erickson, Algorithms, Section 11.4).
 * Usage: gcc -O2 -o main main.c && ./main  -- schedules a built-in instance.
 * Layers: s -> class (1) -> big-enough room (1) -> (room, slot) (1) -> (available proctor, slot) (1)
 * -> proctor (1 per slot) -> t (LOAD). */
#include <stdio.h>

#define MAXN 40

/* Edmonds-Karp on an n x n capacity matrix; cap becomes the residual matrix. */
static int max_flow(int n, int cap[MAXN][MAXN], int s, int t) {
    int total = 0;
    for (;;) {
        int parent[MAXN], queue[MAXN], head = 0, tail = 0;
        for (int v = 0; v < n; v++) parent[v] = -1;
        parent[s] = s;
        queue[tail++] = s;
        while (head < tail) {
            int u = queue[head++];
            for (int v = 0; v < n; v++) if (cap[u][v] > 0 && parent[v] == -1) { parent[v] = u; queue[tail++] = v; }
        }
        if (parent[t] == -1) return total;
        int b = 1 << 30;
        for (int v = t; v != s; v = parent[v]) if (cap[parent[v]][v] < b) b = cap[parent[v]][v];
        for (int v = t; v != s; v = parent[v]) { cap[parent[v]][v] -= b; cap[v][parent[v]] += b; }
        total += b;
    }
}

/* Vertices reachable from s in the residual graph (the source side of a minimum cut). */
static void reachable(int n, int cap[MAXN][MAXN], int s, int reach[MAXN]) {
    int stack[MAXN], top = 0;
    for (int v = 0; v < n; v++) reach[v] = 0;
    reach[s] = 1;
    stack[top++] = s;
    while (top > 0) {
        int u = stack[--top];
        for (int v = 0; v < n; v++) if (cap[u][v] > 0 && !reach[v]) { reach[v] = 1; stack[top++] = v; }
    }
}

/* Follows one unit of flow from "from" to "to", consuming it; returns the number of vertices. */
static int walk(int flow[MAXN][MAXN], int from, int to, int path[MAXN]) {
    int m = 0, u = from;
    path[m++] = from;
    while (u != to) {
        int v = 0;
        while (flow[u][v] <= 0) v++;
        flow[u][v]--;
        path[m++] = v;
        u = v;
    }
    return m;
}

static void print_path(const char *prefix, const int *path, int m) {
    printf("%s", prefix);
    for (int i = 0; i < m; i++) printf(i ? " -> %d" : "%d", path[i]);
    printf("\n");
}

#define C 4
#define R 3
#define P 3
#define SLOTS 2
#define LOAD 2
static const int ENROLL[C] = {30, 60, 45, 20}, ROOM_CAP[R] = {50, 70, 25};
static const int AVAIL[P][SLOTS] = {{1, 0}, {1, 1}, {0, 1}}; /* AVAIL[q][k] = 1 if proctor q can work slot k */
#define CLS(i) (1 + (i))
#define ROOM(j) (1 + C + (j))
#define RS(j, k) (1 + C + R + (j) * SLOTS + (k))
#define PS(q, k) (1 + C + R + R * SLOTS + (q) * SLOTS + (k))
#define PROC(q) (1 + C + R + R * SLOTS + P * SLOTS + (q))
static int cap[MAXN][MAXN], orig[MAXN][MAXN], flow[MAXN][MAXN];

int main(void) {
    int n = 1 + C + R + R * SLOTS + P * SLOTS + P + 1, s = 0, t = n - 1;
    for (int i = 0; i < C; i++) {
        cap[s][CLS(i)] = 1;
        for (int j = 0; j < R; j++) if (ROOM_CAP[j] >= ENROLL[i]) cap[CLS(i)][ROOM(j)] = 1;
    }
    for (int j = 0; j < R; j++)
        for (int k = 0; k < SLOTS; k++) {
            cap[ROOM(j)][RS(j, k)] = 1; /* room j hosts one exam per slot */
            for (int q = 0; q < P; q++) if (AVAIL[q][k]) cap[RS(j, k)][PS(q, k)] = 1;
        }
    for (int q = 0; q < P; q++) {
        for (int k = 0; k < SLOTS; k++) cap[PS(q, k)][PROC(q)] = 1; /* proctor q works one exam per slot */
        cap[PROC(q)][t] = LOAD;
    }
    for (int u = 0; u < n; u++) for (int v = 0; v < n; v++) orig[u][v] = cap[u][v];
    int scheduled = max_flow(n, cap, s, t);
    for (int u = 0; u < n; u++) for (int v = 0; v < n; v++) flow[u][v] = orig[u][v] > cap[u][v] ? orig[u][v] - cap[u][v] : 0;
    printf("Exam scheduling: %d classes, %d rooms, %d slots, %d proctors (load <= %d)\n", C, R, SLOTS, P, LOAD);
    printf("exams scheduled = max flow = %d of %d\n", scheduled, C);
    for (int i = 0; i < C; i++) {
        if (flow[s][CLS(i)] == 0) { printf("  class %d (%d students): cannot be scheduled\n", i, ENROLL[i]); continue; }
        int path[MAXN];
        walk(flow, CLS(i), t, path); /* follow this class's unit of flow */
        int j = path[1] - ROOM(0), k = (path[2] - RS(0, 0)) % SLOTS, q = (path[3] - PS(0, 0)) / SLOTS;
        printf("  class %d (%d students): room %d (%d seats), slot %d, proctor %d\n", i, ENROLL[i], j, ROOM_CAP[j], k, q);
    }
    (void)reachable;
    (void)print_path;
    return 0;
}

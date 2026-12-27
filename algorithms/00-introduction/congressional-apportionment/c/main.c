/* Huntington-Hill congressional apportionment (Erickson, Algorithms, Section 0.3).
 * Usage: gcc -O2 -o main main.c -lm && ./main [R]  -- R = total number of seats (default 30). */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define N 6
static const char *STATES[N] = {"Alpha", "Bravo", "Charlie", "Delta", "Echo", "Foxtrot"};
static const long long POP[N] = {4802982, 721523, 6392017, 2915918, 37253956, 1052567};

/* Huntington-Hill priority P / sqrt(r(r+1)). */
static double priority(long long pop, int reps) { return (double)pop / sqrt((double)reps * (reps + 1)); }

static void apportion(const long long *pop, int n, int seats, int *rep, int log) {
    for (int s = 0; s < n; s++) rep[s] = 1; /* every state gets its first representative */
    for (int seat = n + 1; seat <= seats; seat++) {
        int best = 0; /* EXTRACTMAX by linear scan (ties -> lowest index) */
        for (int s = 1; s < n; s++)
            if (priority(pop[s], rep[s]) > priority(pop[best], rep[best])) best = s;
        if (log) printf("  seat %2d -> %-8s priority %lld\n", seat, STATES[best], (long long)floor(priority(pop[best], rep[best])));
        rep[best]++;
    }
}

int main(int argc, char **argv) {
    int seats = argc > 1 ? atoi(argv[1]) : 30;
    int rep[N];
    long long total = 0;
    printf("Huntington-Hill apportionment of %d seats\n", seats);
    apportion(POP, N, seats, rep, 1);
    for (int i = 0; i < N; i++) total += POP[i];
    for (int i = 0; i < N; i++) {
        long long quota = POP[i] * seats * 1000 / total; /* exact quota x 1000 */
        printf("%-8s pop %9lld quota %lld.%03lld seats %d\n", STATES[i], POP[i], quota / 1000, quota % 1000, rep[i]);
    }
    return 0;
}

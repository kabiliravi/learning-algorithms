/* Exponentiation: SlowPower vs Pingala's (divide and conquer) vs Peasant (repeated squaring)
 * (Erickson, Algorithms, Section 1.10). Computes a^n mod P with P = 1_000_000_007.
 * Usage: gcc -O2 -o main main.c && ./main [A N]  -- computes A^N mod P (N >= 1). */
#include <stdio.h>
#include <stdlib.h>

typedef unsigned long long u64;
#define P 1000000007ULL

static u64 mults; /* multiplications performed */

static u64 mul(u64 x, u64 y) { mults++; return x * y % P; }

static u64 slow_power(u64 a, u64 n) {
    u64 x = a;
    for (u64 i = 1; i < n; i++) x = mul(x, a);
    return x;
}

/* a^n = (a^(n/2))^2, times a if n is odd. */
static u64 pingala_power(u64 a, u64 n) {
    if (n == 1) return a;
    u64 x = pingala_power(a, n / 2);
    return n % 2 == 0 ? mul(x, x) : mul(mul(x, x), a);
}

/* a^n = (a^2)^(n/2), times a if n is odd. */
static u64 peasant_power(u64 a, u64 n) {
    if (n == 1) return a;
    if (n % 2 == 0) return peasant_power(mul(a, a), n / 2);
    return mul(peasant_power(mul(a, a), n / 2), a);
}

int main(int argc, char **argv) {
    u64 cases[5][2] = {{3, 13}, {2, 100}, {5, 1}, {7, 1000000}, {123456789, P - 1}};
    int count = 5;
    printf("Exponentiation mod %llu\n", P);
    if (argc == 3) {
        cases[0][0] = strtoull(argv[1], NULL, 10);
        cases[0][1] = strtoull(argv[2], NULL, 10);
        count = 1;
    }
    for (int i = 0; i < count; i++) {
        u64 a = cases[i][0], n = cases[i][1];
        mults = 0;
        u64 r1 = pingala_power(a % P, n), m1 = mults;
        mults = 0;
        u64 r2 = peasant_power(a % P, n), m2 = mults;
        char slow[32] = "skipped";
        if (n <= 1000000) {
            mults = 0;
            if (slow_power(a % P, n) != r1) { fprintf(stderr, "mismatch\n"); return 1; }
            snprintf(slow, sizeof slow, "%llu", mults);
        }
        if (r1 != r2) { fprintf(stderr, "mismatch\n"); return 1; }
        printf("%llu^%llu = %llu | multiplications: slow %s, pingala %llu, peasant %llu\n", a, n, r1, slow, m1, m2);
    }
    return 0;
}

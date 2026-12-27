/* Recursion trees: evaluate T(n) = a T(n/2) + n^c exactly and compare level sums
 * with the closed form (Erickson, Algorithms, Section 1.7).
 * Usage: gcc -O2 -o main main.c && ./main [K]  -- also checks n = 2^0 .. 2^K (default 20). */
#include <stdio.h>
#include <stdlib.h>

typedef long long ll;

static ll ipow(ll x, int e) { ll r = 1; while (e-- > 0) r *= x; return r; }

/* Direct recursive evaluation with T(1) = 1. */
static ll T(ll a, int c, ll n) { return n == 1 ? 1 : a * T(a, c, n / 2) + ipow(n, c); }

static ll closed(int which, ll n, int k) {
    switch (which) {
    case 0: return n * k + n;
    case 1: return 2 * n - 1;
    case 2: case 3: return 2 * n * n - n;
    default: return 3 * ipow(3, k) - 2 * n;
    }
}

int main(int argc, char **argv) {
    int kmax = argc > 1 ? atoi(argv[1]) : 20;
    const ll A[] = {2, 1, 2, 4, 3};
    const int C[] = {1, 1, 2, 1, 1};
    const char *DESC[] = {
        "T(n) = 2 T(n/2) + n    equal levels      -> Theta(n log n)",
        "T(n) = 1 T(n/2) + n    decreasing levels -> Theta(n)",
        "T(n) = 2 T(n/2) + n^2  decreasing levels -> Theta(n^2)",
        "T(n) = 4 T(n/2) + n    increasing levels -> Theta(n^2)",
        "T(n) = 3 T(n/2) + n    increasing levels -> Theta(n^lg 3)"};
    printf("Recursion trees, T(1) = 1, n a power of 2\n");
    for (int r = 0; r < 5; r++) {
        printf("%s\n  level sums for n = 16:", DESC[r]);
        ll nodes = 1, size = 16, total = 0;
        while (size > 1) { /* a^d nodes, each doing (n/2^d)^c work */
            ll s = nodes * ipow(size, C[r]);
            printf(" %lld", s);
            total += s; nodes *= A[r]; size /= 2;
        }
        printf(" %lld (total %lld)\n", nodes, total + nodes); /* a^L leaves */
        int ok = 1;
        for (int k = 0; k <= kmax; k++) if (T(A[r], C[r], 1LL << k) != closed(r, 1LL << k, k)) ok = 0;
        printf("  T(16) = %lld; closed form matches for n = 2^0..2^%d: %s\n", T(A[r], C[r], 16), kmax, ok ? "yes" : "no");
    }
    return 0;
}

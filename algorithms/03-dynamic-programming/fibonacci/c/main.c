/* Fibonacci numbers: backtracking vs memoization vs dynamic programming vs matrix powers
 * (Erickson, Algorithms, Sections 3.1 and 3.2).
 * Usage: gcc -O2 -o main main.c && ./main [N]  -- 0 <= N <= 92 so F(N) fits in 64 bits. */
#include <stdio.h>
#include <stdlib.h>

typedef long long ll;
static ll calls, mults;
static ll memo[100];
static int have[100], entries;

static ll rec_fibo(int n) { calls++; return n < 2 ? n : rec_fibo(n - 1) + rec_fibo(n - 2); }

static ll mem_fibo(int n) {
    if (n < 2) return n;
    if (!have[n]) { memo[n] = mem_fibo(n - 1) + mem_fibo(n - 2); have[n] = 1; entries++; }
    return memo[n];
}

static ll iter_fibo(int n) {
    ll f[100] = {0, 1};
    for (int i = 2; i <= n; i++) f[i] = f[i - 1] + f[i - 2];
    return f[n];
}

static ll iter_fibo2(int n) { /* remember only the last two values */
    ll prev = 1, curr = 0;
    for (int i = 0; i < n; i++) { ll next = prev + curr; prev = curr; curr = next; }
    return curr;
}

typedef struct { ll m[2][2]; } Mat;

static Mat mat_mul(Mat a, Mat b) {
    mults++;
    Mat r;
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++) r.m[i][j] = a.m[i][0] * b.m[0][j] + a.m[i][1] * b.m[1][j];
    return r;
}

/* m^n for n >= 1 by repeated squaring. */
static Mat mat_pow(Mat m, int n) {
    if (n == 1) return m;
    Mat half = mat_pow(m, n / 2), sq = mat_mul(half, half);
    return n % 2 == 0 ? sq : mat_mul(sq, m);
}

/* [[0,1],[1,1]]^n = [[F(n-1), F(n)], [F(n), F(n+1)]]. */
static ll fast_fibo(int n) {
    Mat q = {{{0, 1}, {1, 1}}};
    return n == 0 ? 0 : mat_pow(q, n).m[0][1];
}

int main(int argc, char **argv) {
    int n = argc > 1 ? atoi(argv[1]) : 90;
    int ks[] = {0, 1, 2, 5, 10, 15, 20, 25};
    printf("Fibonacci numbers\n   n | F(n)  | RECFIBO calls\n");
    for (int t = 0; t < 8; t++) {
        calls = 0;
        ll f = rec_fibo(ks[t]);
        printf("%4d | %-5lld | %lld\n", ks[t], f, calls);
    }
    ll v = mem_fibo(n);
    printf("MEMFIBO(%d)   = %lld (%d memo entries)\n", n, v, entries);
    printf("ITERFIBO(%d)  = %lld\n", n, iter_fibo(n));
    printf("ITERFIBO2(%d) = %lld\n", n, iter_fibo2(n));
    mults = 0;
    ll f = fast_fibo(n);
    printf("FASTFIBO(%d)  = %lld (%lld 2x2 matrix multiplications)\n", n, f, mults);
    return 0;
}

/* Karatsuba fast multiplication on decimal digit arrays (Erickson, Algorithms, Section 1.9).
 * Usage: gcc -O2 -o main main.c && ./main [X Y]  -- multiplies two non-negative decimal integers.
 * Digits are stored little-endian: d[0] is the ones digit. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { int *d; int n; } Num;

static long long count; /* single-digit multiplications performed */

static Num make(int n) { Num r = {calloc(n > 0 ? n : 1, sizeof(int)), n}; return r; }
static void trim(Num *a) { while (a->n > 1 && a->d[a->n - 1] == 0) a->n--; }
static int at(Num a, int i) { return i < a.n ? a.d[i] : 0; }

static Num add(Num a, Num b) {
    int n = (a.n > b.n ? a.n : b.n) + 1, carry = 0;
    Num r = make(n);
    for (int i = 0; i < n; i++) {
        int s = at(a, i) + at(b, i) + carry;
        r.d[i] = s % 10;
        carry = s / 10;
    }
    trim(&r);
    return r;
}

/* a - b, assuming a >= b. */
static Num sub(Num a, Num b) {
    Num r = make(a.n);
    int borrow = 0;
    for (int i = 0; i < a.n; i++) {
        int s = a.d[i] - at(b, i) - borrow;
        borrow = s < 0;
        r.d[i] = s + 10 * borrow;
    }
    trim(&r);
    return r;
}

static Num shift(Num a, int k) { /* multiply by 10^k */
    Num r = make(a.n + k);
    memcpy(r.d + k, a.d, a.n * sizeof(int));
    return r;
}

static Num slice(Num a, int lo, int hi) { /* copy of digits lo..hi-1, zero padded */
    Num r = make(hi - lo);
    for (int i = lo; i < hi; i++) r.d[i - lo] = at(a, i);
    return r;
}

static Num karatsuba(Num x, Num y) {
    int n = x.n > y.n ? x.n : y.n;
    if (n == 1) {
        count++;
        int p = x.d[0] * y.d[0];
        Num r = make(2);
        r.d[0] = p % 10; r.d[1] = p / 10;
        trim(&r);
        return r;
    }
    int m = n / 2; /* x = x1*10^m + x0 */
    Num x0 = slice(x, 0, m), x1 = slice(x, m, n), y0 = slice(y, 0, m), y1 = slice(y, m, n);
    Num a = karatsuba(x1, y1), b = karatsuba(x0, y0);
    Num sx = add(x0, x1), sy = add(y0, y1);
    Num c = karatsuba(sx, sy);
    Num t = sub(c, a), e = sub(t, b); /* e = x1*y0 + x0*y1 */
    Num s1 = shift(a, 2 * m), s2 = shift(e, m), u = add(s1, s2), r = add(u, b);
    Num all[] = {x0, x1, y0, y1, a, b, sx, sy, c, t, e, s1, s2, u};
    for (int i = 0; i < 14; i++) free(all[i].d);
    return r;
}

static Num from_string(const char *s) {
    int n = (int)strlen(s);
    Num r = make(n);
    for (int i = 0; i < n; i++) r.d[i] = s[n - 1 - i] - '0';
    return r;
}

static void print_num(Num a) { for (int i = a.n - 1; i >= 0; i--) putchar('0' + a.d[i]); }

static void run(const char *a, const char *b) {
    Num x = from_string(a), y = from_string(b);
    count = 0;
    Num p = karatsuba(x, y);
    printf("%s x %s = ", a, b);
    print_num(p);
    printf(" (%lld digit products)\n", count);
    free(x.d); free(y.d); free(p.d);
}

int main(int argc, char **argv) {
    printf("Karatsuba multiplication\n");
    if (argc == 3) { run(argv[1], argv[2]); return 0; }
    run("1234", "5678");
    run("0", "12345");
    run("3141592653589793238462643383279", "2718281828459045235360287471352");
    printf("digits n | Karatsuba digit products | schoolbook n^2\n");
    for (int n = 1; n <= 256; n *= 2) {
        Num x = make(n), y = make(n);
        for (int i = 0; i < n; i++) { x.d[i] = (i * 7 + 3) % 10; y.d[i] = (i * 3 + 1) % 10; }
        count = 0;
        Num p = karatsuba(x, y);
        printf("%8d | %24lld | %14d\n", n, count, n * n);
        free(x.d); free(y.d); free(p.d);
    }
    return 0;
}

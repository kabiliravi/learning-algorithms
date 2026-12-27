/* Peasant multiplication / duplation and mediation (Erickson, Algorithms, Section 0.2).
 * Usage: gcc -O2 -o main main.c && ./main [X Y]  -- X and Y are non-negative integers. */
#include <stdio.h>
#include <stdlib.h>

static unsigned long long peasant_multiply(unsigned long long x, unsigned long long y, int trace) {
    unsigned long long prod = 0;
    while (x > 0) {
        int odd = x % 2 == 1;
        if (odd) prod += y;
        if (trace) printf("  x=%-6llu y=%-8llu %s  prod=%llu\n", x, y, odd ? "odd -> add" : "even", prod);
        x /= 2; /* mediation: halve */
        y += y; /* duplation: double */
    }
    return prod;
}

int main(int argc, char **argv) {
    unsigned long long pairs[4][2] = {{123, 456}, {0, 7}, {1, 99}, {65535, 65537}};
    int count = 4;
    printf("Peasant multiplication (duplation and mediation)\n");
    if (argc == 3) {
        pairs[0][0] = strtoull(argv[1], NULL, 10);
        pairs[0][1] = strtoull(argv[2], NULL, 10);
        count = 1;
    }
    for (int t = 0; t < count; t++)
        printf("%llu x %llu = %llu\n", pairs[t][0], pairs[t][1], peasant_multiply(pairs[t][0], pairs[t][1], t == 0));
    return 0;
}

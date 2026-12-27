/* Tower of Hanoi (Erickson, Algorithms, Section 1.3).
 * Usage: gcc -O2 -o main main.c && ./main [N]  -- prints the moves for N disks (default 3). */
#include <stdio.h>
#include <stdlib.h>

static long long count; /* number of moves made so far */

static void hanoi(int n, char src, char dst, char tmp, int print) {
    if (n > 0) {
        hanoi(n - 1, src, tmp, dst, print); /* move the n-1 smaller disks out of the way */
        count++;                            /* move the largest disk */
        if (print && count <= 32) printf("  move disk %d from %c to %c\n", n, src, dst);
        hanoi(n - 1, tmp, dst, src, print); /* move the smaller disks back on top */
    }
}

int main(int argc, char **argv) {
    int n = argc > 1 ? atoi(argv[1]) : 3;
    printf("Tower of Hanoi with %d disks: %lld moves\n", n, (1LL << n) - 1);
    count = 0;
    hanoi(n, 'A', 'C', 'B', 1);
    if (count > 32) printf("  ...\n");
    for (int k = 1; k <= 10; k++) {
        count = 0;
        hanoi(k, 'A', 'C', 'B', 0);
        printf("T(%d) = %lld = 2^%d - 1\n", k, count, k);
    }
    return 0;
}

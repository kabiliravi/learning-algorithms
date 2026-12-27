/* Flood fill as a graph reduction: pixels are vertices, 4-neighbors of the same color are edges
 * (Erickson, Algorithms, Section 5.7).
 * Usage: gcc -O2 -o main main.c && ./main [ROW COL]  -- fill the region of pixel (ROW, COL) with '*'. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ROWS 6
#define COLS 10
static char img[ROWS][COLS + 1];

/* Recolor the 4-connected region of (r, c); returns the number of pixels changed. */
static int flood_fill(int r, int c, char color) {
    char old = img[r][c];
    if (old == color) return 0;
    static int stack[4 * ROWS * COLS + 1][2];
    int top = 0, changed = 0;
    stack[top][0] = r; stack[top++][1] = c;
    while (top > 0) { /* whatever-first search on the implicit grid graph */
        top--;
        int i = stack[top][0], j = stack[top][1];
        if (i >= 0 && i < ROWS && j >= 0 && j < COLS && img[i][j] == old) {
            img[i][j] = color;
            changed++;
            int nb[4][2] = {{i - 1, j}, {i + 1, j}, {i, j - 1}, {i, j + 1}};
            for (int k = 0; k < 4; k++) { stack[top][0] = nb[k][0]; stack[top++][1] = nb[k][1]; }
        }
    }
    return changed;
}

int main(int argc, char **argv) {
    const char *image[ROWS] = {"..##......", ".#..#..##.", ".#..#.#..#", "..##..#..#", "......#.#.", ".###...#.."};
    for (int i = 0; i < ROWS; i++) strcpy(img[i], image[i]);
    int seeds[3][3] = {{1, 2, '*'}, {2, 7, 'o'}, {0, 0, '~'}}, nseeds = 3;
    if (argc == 3) { seeds[0][0] = atoi(argv[1]); seeds[0][1] = atoi(argv[2]); nseeds = 1; }
    printf("Flood fill\nbefore:\n");
    for (int i = 0; i < ROWS; i++) printf("  %s\n", img[i]);
    for (int s = 0; s < nseeds; s++)
        printf("fill (%d,%d) with '%c': %d pixels\n", seeds[s][0], seeds[s][1], seeds[s][2],
               flood_fill(seeds[s][0], seeds[s][1], (char)seeds[s][2]));
    printf("after:\n");
    for (int i = 0; i < ROWS; i++) printf("  %s\n", img[i]);
    return 0;
}

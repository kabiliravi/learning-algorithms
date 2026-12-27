/* Text segmentation (interpunctio verborum) by backtracking (Erickson, Algorithms, Section 2.5).
 * Usage: gcc -O2 -o main main.c && ./main [TEXT]  -- splits TEXT into words of the built-in dictionary. */
#include <stdio.h>
#include <string.h>

static const char *WORDS[] = {"a", "and", "art", "at", "bot", "both", "ear", "earth", "hand", "hands", "he", "hear",
                              "heart", "pin", "sat", "saturn", "spin", "than", "turn", "urn", "urns"};
#define NWORDS (sizeof WORDS / sizeof WORDS[0])
static long calls;
static int cuts[256], ncuts; /* end positions of the words found */

/* Is s[i..j) a dictionary word? */
static int is_word(const char *s, int i, int j) {
    for (size_t w = 0; w < NWORDS; w++)
        if ((int)strlen(WORDS[w]) == j - i && strncmp(WORDS[w], s + i, j - i) == 0) return 1;
    return 0;
}

/* Can s[i..n) be split into words? Records the cut positions. Tries shorter words first. */
static int splittable(const char *s, int n, int i) {
    calls++;
    if (i == n) return 1;
    for (int j = i + 1; j <= n; j++) {
        if (is_word(s, i, j)) {
            cuts[ncuts++] = j;
            if (splittable(s, n, j)) return 1;
            ncuts--;
        }
    }
    return 0;
}

/* Number of different ways to split s[i..n) into words. */
static long count_splits(const char *s, int n, int i) {
    if (i == n) return 1;
    long total = 0;
    for (int j = i + 1; j <= n; j++) if (is_word(s, i, j)) total += count_splits(s, n, j);
    return total;
}

static void run(const char *s) {
    int n = (int)strlen(s);
    calls = 0; ncuts = 0;
    printf("\"%s\": ", s);
    if (splittable(s, n, 0)) {
        int start = 0;
        for (int k = 0; k < ncuts; k++) {
            printf(k ? " %.*s" : "%.*s", cuts[k] - start, s + start);
            start = cuts[k];
        }
    } else {
        printf("not splittable");
    }
    printf(" (%ld calls, %ld segmentations)\n", calls, count_splits(s, n, 0));
}

int main(int argc, char **argv) {
    printf("Text segmentation (backtracking)\n");
    if (argc > 1) { run(argv[1]); return 0; }
    run("bothearthandsaturnspin");
    run("heartsatspin");
    run("earthurnsx");
    run("");
    return 0;
}

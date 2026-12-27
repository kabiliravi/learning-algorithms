/* Text segmentation by dynamic programming (Erickson, Algorithms, Section 3.3).
 * Usage: gcc -O2 -o main main.c && ./main [TEXT]  -- splits TEXT into words of the built-in dictionary. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char *WORDS[] = {"a", "and", "art", "at", "bot", "both", "ear", "earth", "hand", "hands", "he", "hear",
                              "heart", "pin", "sat", "saturn", "spin", "than", "turn", "urn", "urns"};
#define NWORDS (sizeof WORDS / sizeof WORDS[0])

static int is_word(const char *s, int i, int j) {
    for (size_t w = 0; w < NWORDS; w++)
        if ((int)strlen(WORDS[w]) == j - i && strncmp(WORDS[w], s + i, j - i) == 0) return 1;
    return 0;
}

static void run(const char *s) {
    int n = (int)strlen(s);
    char *split = calloc(n + 1, 1);
    long long *count = calloc(n + 1, sizeof(long long));
    split[n] = 1;
    count[n] = 1;
    for (int i = n - 1; i >= 0; i--) /* each entry depends only on entries to its right */
        for (int j = i + 1; j <= n; j++)
            if (is_word(s, i, j)) { split[i] |= split[j]; count[i] += count[j]; }
    printf("\"%s\": ", s);
    if (!split[0]) {
        printf("not splittable (0 segmentations)\n");
    } else {
        for (int i = 0; i < n;) { /* reconstruct: shortest valid first word */
            int j = i + 1;
            while (!(is_word(s, i, j) && split[j])) j++;
            printf(i ? " %.*s" : "%.*s", j - i, s + i);
            i = j;
        }
        printf(" (%lld segmentations)\n", count[0]);
    }
    free(split); free(count);
}

int main(int argc, char **argv) {
    printf("Text segmentation (dynamic programming)\n");
    if (argc > 1) { run(argv[1]); return 0; }
    run("bothearthandsaturnspin");
    run("heartsatspin");
    run("earthurnsx");
    run("");
    char big[61] = "";
    for (int k = 0; k < 12; k++) strcat(big, "heart");
    run(big);
    return 0;
}

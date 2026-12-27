/* Huffman codes: optimal prefix-free binary codes (Erickson, Algorithms, Section 4.4).
 * Usage: gcc -O2 -o main main.c && ./main [TEXT]
 * Ties are broken by node id (leaves in sorted symbol order, then merged nodes in creation order). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXNODES 512
static int freq[MAXNODES], left_[MAXNODES], right_[MAXNODES], nnodes;
static unsigned char symbol[256];
static char codes[256][256];
static int active[MAXNODES], nactive;

static int extract_min(void) {
    int best = 0;
    for (int k = 1; k < nactive; k++) {
        int v = active[k], b = active[best];
        if (freq[v] < freq[b] || (freq[v] == freq[b] && v < b)) best = k;
    }
    int v = active[best];
    memmove(active + best, active + best + 1, (nactive - best - 1) * sizeof(int));
    nactive--;
    return v;
}

static void assign(int v, char *prefix, int depth) {
    if (left_[v] == -1) {
        if (depth == 0) strcpy(codes[symbol[v]], "0"); /* a one-symbol alphabet still needs one bit */
        else { prefix[depth] = '\0'; strcpy(codes[symbol[v]], prefix); }
        return;
    }
    prefix[depth] = '0'; assign(left_[v], prefix, depth + 1);
    prefix[depth] = '1'; assign(right_[v], prefix, depth + 1);
}

int main(int argc, char **argv) {
    const char *text = argc > 1 ? argv[1] : "she sells sea shells by the sea shore";
    int count[256] = {0}, k = 0;
    for (const unsigned char *p = (const unsigned char *)text; *p; p++) count[*p]++;
    for (int c = 0; c < 256; c++)
        if (count[c]) { symbol[k] = (unsigned char)c; freq[k] = count[c]; left_[k] = right_[k] = -1; active[k] = k; k++; }
    nnodes = nactive = k;
    while (nactive > 1) { /* merge the two least frequent subtrees */
        int x = extract_min(), y = extract_min();
        freq[nnodes] = freq[x] + freq[y]; left_[nnodes] = x; right_[nnodes] = y;
        active[nactive++] = nnodes++;
    }
    char prefix[256];
    if (k > 0) assign(active[0], prefix, 0);
    printf("Huffman code for \"%s\"\n", text);
    for (int i = 0; i < k; i++) printf("  '%c' freq %2d code %s\n", symbol[i], freq[i], codes[symbol[i]]);
    size_t n = strlen(text), total = 0;
    for (size_t i = 0; i < n; i++) total += strlen(codes[(unsigned char)text[i]]);
    char *bits = malloc(total + 1);
    bits[0] = '\0';
    for (size_t i = 0, pos = 0; i < n; i++) {
        size_t l = strlen(codes[(unsigned char)text[i]]);
        memcpy(bits + pos, codes[(unsigned char)text[i]], l);
        pos += l;
        bits[pos] = '\0';
    }
    int width = 1;
    while ((1 << width) < k) width++;
    printf("encoded length %zu bits (fixed-length code: %zu bits)\n", total, (size_t)width * n);
    printf("first bits %.48s\n", bits);
    /* Decode by walking the tree from the root: prefix-free means each leaf ends a symbol. */
    char *out = malloc(n + 1);
    size_t m = 0;
    int v = k > 0 ? active[0] : -1;
    for (size_t i = 0; i < total; i++) {
        if (left_[v] != -1) v = bits[i] == '0' ? left_[v] : right_[v];
        if (left_[v] == -1) { out[m++] = (char)symbol[v]; v = active[0]; }
    }
    out[m] = '\0';
    printf("decodes correctly: %s\n", strcmp(out, text) == 0 ? "yes" : "no");
    free(bits); free(out);
    return 0;
}

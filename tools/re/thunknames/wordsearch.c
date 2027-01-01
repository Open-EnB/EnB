/* wordsearch.py's search: wordsearch job.txt words.txt suffixes.txt depth K part nparts
   job: "LHASH maxp split M" then M lines: "lo hi nparts part0\tpart1..." (parts of the template split at {}). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

static uint32_t P, MAXP, SPLIT;
static inline uint32_t step(uint32_t h, int c) { return h + ((uint32_t)c << 18) + c + ((h >> 1) ^ h); }
static inline uint32_t st(uint32_t h, const char *s, int n) { for (int i = 0; i < n; i++) h = step(h, (signed char)s[i]); return h; }

typedef struct { uint32_t lo, hi, h0; int np; char *part[12]; int len[12]; } Test;
static Test T[32];
static int M, K, DEPTH;
static char **W, **S;
static int *WL, *SL, NW, NS;

static char **readl(const char *f, int *n, int **len) {
    FILE *fp = fopen(f, "r");
    if (!fp) exit(2);
    int cap = 1024; *n = 0;
    char **v = malloc(cap * sizeof *v), b[512];
    while (fgets(b, sizeof b, fp)) {
        b[strcspn(b, "\r\n")] = 0;
        if (*n == cap) v = realloc(v, (cap *= 2) * sizeof *v);
        v[(*n)++] = _strdup(strcmp(b, "-") ? b : "");
    }
    fclose(fp);
    *len = malloc(*n * sizeof **len);
    for (int i = 0; i < *n; i++) (*len)[i] = (int)strlen(v[i]);
    return v;
}

static void leaf(const char *name, int n, const uint32_t *pre) {
    for (int s = 0; s < NS; s++) {
        int hits = 0, left = M;
        char full[256];
        int fl = -1;
        for (int t = 0; t < M; t++, left--) {
            if (hits + left < K) break;
            Test *x = &T[t];
            uint32_t h = st(pre[t], S[s], SL[s]);
            if (x->np > 1) {
                if (fl < 0) { memcpy(full, name, n); memcpy(full + n, S[s], SL[s]); fl = n + SL[s]; }
                h = st(h, x->part[1], x->len[1]);
                for (int k = 2; k < x->np; k++) h = st(st(h, full, fl), x->part[k], x->len[k]);
            }
            h %= P;
            uint32_t b = h % MAXP;
            if (b < SPLIT) b = h % (2 * MAXP);
            if (b >= x->lo && b <= x->hi) hits++;
        }
        if (hits >= K) printf("%.*s%s\n", n, name, S[s]);
    }
}

static void rec(char *name, int n, const uint32_t *pre, int d) {
    uint32_t nx[32];
    for (int w = 0; w < NW; w++) {
        if (n + WL[w] > 150) continue;
        memcpy(name + n, W[w], WL[w]);
        for (int t = 0; t < M; t++) nx[t] = st(pre[t], W[w], WL[w]);
        leaf(name, n + WL[w], nx);
        if (d + 1 < DEPTH) rec(name, n + WL[w], nx, d + 1);
    }
}

int main(int argc, char **argv) {
    FILE *fp = fopen(argv[1], "r");
    if (!fp || fscanf(fp, "%u %u %u %d", &P, &MAXP, &SPLIT, &M) != 4) return 2;
    for (int t = 0; t < M; t++) {
        Test *x = &T[t];
        static char line[8192];
        if (fscanf(fp, "%u %u %d ", &x->lo, &x->hi, &x->np) != 3 || !fgets(line, sizeof line, fp)) return 2;
        line[strcspn(line, "\r\n")] = 0;
        char *p = line;
        for (int k = 0; k < x->np; k++) {
            char *e = strchr(p, '\t');
            if (e) *e = 0;
            x->part[k] = _strdup(p);
            x->len[k] = (int)strlen(p);
            p = e ? e + 1 : p + strlen(p);
        }
        x->h0 = st(0, x->part[0], x->len[0]);
    }
    W = readl(argv[2], &NW, &WL);
    S = readl(argv[3], &NS, &SL);
    DEPTH = atoi(argv[4]);
    K = atoi(argv[5]);
    int part = atoi(argv[6]), nparts = atoi(argv[7]);
    uint32_t pre[32], nx[32];
    char name[256];
    for (int t = 0; t < M; t++) pre[t] = T[t].h0;
    for (int w = part; w < NW; w += nparts) {
        memcpy(name, W[w], WL[w]);
        for (int t = 0; t < M; t++) nx[t] = st(pre[t], W[w], WL[w]);
        leaf(name, WL[w], nx);
        if (DEPTH > 1) rec(name, WL[w], nx, 1);
        fflush(stdout);
    }
    return 0;
}

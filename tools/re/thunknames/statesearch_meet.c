/* Set-based meet in the middle (2026-12-13): many target states (a merged class) expanded backwards by 0..1 word
** into a hash table; every 1..DF word sequence from st(PREFIX) is looked up.
**	statesearch_meet PREFIX DF DB WORDFILE TARGETFILE   (targets: hex states, white space between; env THREADS)
** A name is any concatenation of 1..DF words (forward) and 0..DB words (backward); put suffixes (Class, Struct)
** and joined forms (_Word) in the word file.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <pthread.h>
typedef uint32_t u;
static inline u st(u h, const char *s) { for (; *s; s++) { u c = (u)(int)(signed char)*s; h = h + (c << 18) + c + ((h >> 1) ^ h); } return h; }
static int finv(u y, u *out) {
  int n = 0;
  for (u h0 = 0; h0 < 2; h0++) {
    u h = h0, carry = 0, hi = h0;
    for (int i = 0; i < 31; i++) { u yi = (y >> i) & 1, hn = yi ^ carry, gi = hi ^ hn; carry = (hi & gi) | (hi & carry) | (gi & carry); h |= hn << (i + 1); hi = hn; }
    if (((y >> 31) & 1) == (carry & 1) && (u)(h + (h ^ (h >> 1))) == y) out[n++] = h;
  }
  return n;
}
static char (*wd)[48]; static int W, DF;
typedef struct { u key; int val; } E;   /* val: 0 = target itself, w+1 = one backward word w */
static E *tab; static uint64_t mask, used;
static uint64_t cap_;
static void put(u key, int val) { if (used * 10 > cap_ * 7) return; uint64_t i = ((uint64_t)key * 2654435761u) & mask; while (tab[i].val != -1) { if (tab[i].key == key && tab[i].val == val) return; i = (i + 1) & mask; } tab[i].key = key; tab[i].val = val; used++; }
static pthread_mutex_t mu = PTHREAD_MUTEX_INITIALIZER;
static void lookup(u h, int *seq, int n) {
  uint64_t i = ((uint64_t)h * 2654435761u) & mask;
  while (tab[i].val != -1) {
    if (tab[i].key == h) {
      char b[512] = ""; for (int k = 0; k < n; k++) strcat(b, wd[seq[k]]); if (tab[i].val > 0) strcat(b, wd[tab[i].val - 1]);
      pthread_mutex_lock(&mu); puts(b); pthread_mutex_unlock(&mu);
    }
    i = (i + 1) & mask;
  }
}
static void fwd(u h, int *seq, int d) { for (int w = 0; w < W; w++) { u g = st(h, wd[w]); seq[d] = w; lookup(g, seq, d + 1); if (d + 1 < DF) fwd(g, seq, d + 1); } }
static u H0; static int nextw;
static void *worker(void *a) { int seq[8]; for (;;) { pthread_mutex_lock(&mu); int w = nextw++; pthread_mutex_unlock(&mu); if (w >= W) return 0; u g = st(H0, wd[w]); seq[0] = w; lookup(g, seq, 1); if (DF > 1) fwd(g, seq, 1); } }
static void backw(u h, const char *s, int len, int w) {
  if (len == 0) { put(h, w + 1); return; }
  u c = (u)(int)(signed char)s[len - 1]; u pre[2]; int k = finv(h - (c << 18) - c, pre);
  for (int i = 0; i < k; i++) backw(pre[i], s, len - 1, w);
}
int main(int argc, char **argv) {
  const char *P = argv[1]; DF = atoi(argv[2]); int DB = atoi(argv[3]);
  wd = malloc(48 * 1000000); char b[256];
  FILE *f = fopen(argv[4], "r"); while (fgets(b, sizeof b, f)) { b[strcspn(b, "\n")] = 0; if (*b && strlen(b) < 48 && W < 1000000) strcpy(wd[W++], b); } fclose(f);
  u *T = malloc(4 * 4000000); int NT = 0; f = fopen(argv[5], "r"); while (fscanf(f, "%x", &T[NT]) == 1 && NT < 4000000) NT++; fclose(f);
  uint64_t est = (uint64_t)NT * (DB ? (W + 1) : 1) * 8 + (1 << 20), sz = 1; while (sz < est) sz <<= 1; mask = sz - 1;
  tab = malloc(sz * sizeof(E)); cap_ = sz; for (uint64_t i = 0; i < sz; i++) tab[i].val = -1;
  for (int t = 0; t < NT; t++) { put(T[t], 0); if (DB) for (int w = 0; w < W; w++) backw(T[t], wd[w], strlen(wd[w]), w); }
  fprintf(stderr, "targets %d table entries %llu (size %llu)\n", NT, (unsigned long long)used, (unsigned long long)sz);
  H0 = st(0, P);
  int nth = getenv("THREADS") ? atoi(getenv("THREADS")) : 12; pthread_t th[64];
  for (int i = 0; i < nth; i++) pthread_create(th + i, 0, worker, 0); for (int i = 0; i < nth; i++) pthread_join(th[i], 0);
  return 0;
}

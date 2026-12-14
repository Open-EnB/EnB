/* The hash states a family's unknown must reach (2026-12-13).
** LINK's step h' = h + (h ^ (h >> 1)) + c * (2^18 + 1) inverts with 0..2 preimages, so for each slot every final
** hash that lands in its near part is walked back through the slot's tail (the text after the unknown) to the state
** before the tail. A state that k of the family's slots share is the unknown's state after the common prefix.
** A tail shared by every slot merges start states (the step is not injective): the true state is then one of
** a class of states with the top count, and a search must target the whole class (statesearch.py states).
**	statesearch_enum PRIME KMIN [THREADS] < job   job: "N"; per slot "lo hi nf", then nf tail lines (no \x01)
** Output: state (hex), k, slot list. Memory: about 8 bytes x 1.8M x forms per slot.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <pthread.h>
typedef uint32_t u;
static u PR;
/* all h with h + (h ^ (h>>1)) == y (mod 2^32): returns count, writes out[0..1] */
static int finv(u y, u *out) {
  int n = 0;
  for (u h0 = 0; h0 < 2; h0++) {
    u h = h0, carry = 0, hi = h0;
    int ok = 1;
    for (int i = 0; i < 31; i++) {
      u yi = (y >> i) & 1;
      u hn = yi ^ carry;              /* h_{i+1} */
      u gi = hi ^ hn;
      carry = (hi & gi) | (hi & carry) | (gi & carry);
      h |= hn << (i + 1);
      hi = hn;
    }
    /* bit 31: g_31 = h_31 ^ 0 */
    { u yi = (y >> 31) & 1; u gi = hi; u s = hi ^ gi ^ carry; if (s != yi) ok = 0; }
    if (ok) { u chk = h + (h ^ (h >> 1)); if (chk == y) out[n++] = h; }
  }
  return n;
}
static void back(u h, const signed char *t, int len, uint64_t **buf, size_t *n, size_t *cap, int slot) {
  /* walk t backwards from final h; recursion over preimages */
  if (len == 0) {
    if (*n == *cap) { *cap *= 2; *buf = realloc(*buf, *cap * 8); }
    (*buf)[(*n)++] = ((uint64_t)h << 8) | (uint64_t)slot;
    return;
  }
  int c = t[len - 1];
  u y = h - ((u)c << 18) - (u)c;
  u pre[2];
  int k = finv(y, pre);
  for (int i = 0; i < k; i++) back(pre[i], t, len - 1, buf, n, cap, slot);
}
static int cmp(const void *a, const void *b) { uint64_t x = *(uint64_t *)a, y = *(uint64_t *)b; return x < y ? -1 : x > y; }

typedef struct { int lo, hi, nf; char tails[16][1200]; int tl[16]; uint64_t *buf; size_t n, cap; } Slot;
static Slot *SL; static int NSL; static int nexts; static pthread_mutex_t mu = PTHREAD_MUTEX_INITIALIZER;
static void *worker(void *a) {
  for (;;) {
    pthread_mutex_lock(&mu); int s = nexts++; pthread_mutex_unlock(&mu);
    if (s >= NSL) return 0;
    Slot *x = SL + s; x->cap = 1 << 20; x->n = 0; x->buf = malloc(x->cap * 8);
    for (int bk = x->lo; bk <= x->hi; bk++) {
      u step = (bk >= 6856 && bk < 8192) ? 8192 : 16384;
      if (bk >= 8192 + 6856) continue;
      for (uint64_t m = (u)bk; m < PR; m += step)
        for (uint64_t h = m; h < 0x100000000ULL; h += PR)
          for (int j = 0; j < x->nf; j++) back((u)h, (signed char *)x->tails[j], x->tl[j], &x->buf, &x->n, &x->cap, s);
    }
    qsort(x->buf, x->n, 8, cmp);
    size_t w = 0;
    for (size_t i = 0; i < x->n; i++) if (i == 0 || x->buf[i] != x->buf[w - 1]) x->buf[w++] = x->buf[i];
    x->n = w;
  }
}
int main(int argc, char **argv) {
  PR = (u)strtoul(argv[1], 0, 10);
  int KM = atoi(argv[2]);
  int nth = argc > 3 ? atoi(argv[3]) : 8;
  char b[4096];
  fgets(b, sizeof b, stdin); sscanf(b, "%d", &NSL);
  SL = calloc(NSL, sizeof(Slot));
  for (int s = 0; s < NSL; s++) {
    fgets(b, sizeof b, stdin); sscanf(b, "%d %d %d", &SL[s].lo, &SL[s].hi, &SL[s].nf);
    for (int j = 0; j < SL[s].nf; j++) { fgets(b, sizeof b, stdin); b[strcspn(b, "\n")] = 0; if (j < 16) { strcpy(SL[s].tails[j], b); SL[s].tl[j] = strlen(b); } }
    if (SL[s].nf > 16) SL[s].nf = 16;
  }
  pthread_t th[64]; for (int i = 0; i < nth; i++) pthread_create(th + i, 0, worker, 0); for (int i = 0; i < nth; i++) pthread_join(th[i], 0);
  size_t n = 0; for (int s = 0; s < NSL; s++) n += SL[s].n;
  uint64_t *buf = malloc(n * 8); size_t k = 0;
  for (int s = 0; s < NSL; s++) { memcpy(buf + k, SL[s].buf, SL[s].n * 8); k += SL[s].n; free(SL[s].buf); }
  qsort(buf, n, 8, cmp);
  for (size_t i = 0; i < n;) {
    size_t j = i; u st = (u)(buf[i] >> 8);
    while (j < n && (u)(buf[j] >> 8) == st) j++;
    if ((int)(j - i) >= KM) {
      printf("%08x\t%zu\t", st, j - i);
      for (size_t q = i; q < j; q++) printf("%d%s", (int)(buf[q] & 255), q + 1 < j ? "," : "\n");
    }
    i = j;
  }
  return 0;
}

/*
**	ENBCRT.dll: the exact link's msvcrt.dll for LINK.EXE (C30; tools/vc6/mkenbcrt.py builds it, binary.md §5.15).
**
**	qsort is MSVCRT.dll 6.0's (VC6's qsort.c: CUTOFF 8, the middle element as the pivot, shortsort selecting the
**	maximum); every other export forwards to the system msvcrt.dll (enbcrt.def). LINK.EXE 6.00 sorts the import
**	address table's contributions by DLL name with qsort (0x40F580), which is not stable, so the order depends on
**	the msvcrt.dll the linking machine has: the client was linked with the 6.0 algorithm, Windows 10 / 11's
**	msvcrt.dll 7.0 takes a median of three (tools/vc6/idataorder.py models both). No C runtime of its own: built
**	with /Zl, /nodefaultlib and /noentry.
*/

#define CUTOFF 8			/* partitions of this size or less are sorted by shortsort */

typedef int (__cdecl *COMPARE)(const void *, const void *);

static void swap(char *a, char *b, unsigned width)
{
	char tmp;
	if (a != b) {
		while (width--) {
			tmp = *a;
			*a++ = *b;
			*b++ = tmp;
		}
	}
}

/* Selection sort: the maximum (the first of equal maxima) to the end, then the next. */
static void shortsort(char *lo, char *hi, unsigned width, COMPARE comp)
{
	char *p, *max;
	while (hi > lo) {
		max = lo;
		for (p = lo + width; p <= hi; p += width) {
			if (comp(p, max) > 0) {
				max = p;
			}
		}
		swap(max, hi, width);
		hi -= width;
	}
}

void __cdecl qsort(void *base, unsigned num, unsigned width, COMPARE comp)
{
	char *lo, *hi;
	char *mid;
	char *loguy, *higuy;
	unsigned size;
	char *lostk[30], *histk[30];
	int stkptr;

	if (num < 2 || width == 0) {
		return;
	}
	stkptr = 0;
	lo = (char *)base;
	hi = (char *)base + width * (num - 1);

recurse:
	size = (hi - lo) / width + 1;
	if (size <= CUTOFF) {
		shortsort(lo, hi, width, comp);
	} else {
		mid = lo + (size / 2) * width;
		swap(mid, lo, width);
		loguy = lo;
		higuy = hi + width;
		for (;;) {
			do {
				loguy += width;
			} while (loguy <= hi && comp(loguy, lo) <= 0);
			do {
				higuy -= width;
			} while (higuy > lo && comp(higuy, lo) >= 0);
			if (higuy < loguy) {
				break;
			}
			swap(loguy, higuy, width);
		}
		swap(lo, higuy, width);
		if (higuy - 1 - lo >= hi - loguy) {
			if (lo + width < higuy) {
				lostk[stkptr] = lo;
				histk[stkptr] = higuy - width;
				++stkptr;
			}
			if (loguy < hi) {
				lo = loguy;
				goto recurse;
			}
		} else {
			if (loguy < hi) {
				lostk[stkptr] = loguy;
				histk[stkptr] = hi;
				++stkptr;
			}
			if (lo + width < higuy) {
				hi = higuy - width;
				goto recurse;
			}
		}
	}
	--stkptr;
	if (stkptr >= 0) {
		lo = lostk[stkptr];
		hi = histk[stkptr];
		goto recurse;
	}
}

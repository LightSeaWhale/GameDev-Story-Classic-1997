/* SZDD (Microsoft COMPRESS.EXE) decompressor + deterministic compressor. Shared by the patcher and the build tools. */
#include <stdlib.h>
#include <string.h>
#include "szdd.h"

static const unsigned char MAGIC[9] = {'S','Z','D','D',0x88,0xF0,0x27,0x33,0x41};

int szdd_header(const unsigned char *d, size_t n, unsigned char *missing, unsigned long *size)
{
    if (n < 14 || memcmp(d, MAGIC, 9) != 0) return 0;
    if (missing) *missing = d[9];
    if (size) *size = (unsigned long)d[10] | ((unsigned long)d[11] << 8) | ((unsigned long)d[12] << 16) | ((unsigned long)d[13] << 24);
    return 1;
}

unsigned char *szdd_decompress(const unsigned char *d, size_t n, size_t *outlen)
{
    unsigned char win[4096], miss; unsigned long size; size_t i = 14, o = 0; unsigned wp = 4096 - 16;
    unsigned char *out;
    if (!szdd_header(d, n, &miss, &size) || size > 64u * 1024 * 1024) return NULL;
    out = (unsigned char *)malloc(size ? size : 1);
    if (!out) return NULL;
    memset(win, ' ', sizeof win);
    while (o < size && i < n) {
        unsigned ctl = d[i++]; int bit;
        for (bit = 0; bit < 8 && o < size; bit++) {
            if (ctl & (1u << bit)) {
                if (i >= n) { free(out); return NULL; }
                out[o++] = win[wp] = d[i++]; wp = (wp + 1) & 4095;
            } else {
                unsigned pos, len, k;
                if (i + 1 >= n) { free(out); return NULL; }
                pos = d[i] | ((d[i + 1] & 0xF0u) << 4); len = (d[i + 1] & 0x0Fu) + 3; i += 2;
                for (k = 0; k < len && o < size; k++) {
                    unsigned char c = win[(pos + k) & 4095];
                    out[o++] = win[wp] = c; wp = (wp + 1) & 4095;
                }
            }
        }
    }
    if (o != size) { free(out); return NULL; }
    *outlen = size; return out;
}

/* Greedy LZSS: longest match (<=18, >=3) within the last 4096 bytes of history (history starts as 4096 spaces);
 * ties go to the nearest match. Fully deterministic. */
unsigned char *szdd_compress(const unsigned char *data, size_t n, unsigned char missing, size_t *outlen)
{
    size_t cap = 14 + n + n / 8 + 16, o = 14, i = 0, ctlpos = 0; unsigned ctlbit = 8; unsigned char ctl = 0;
    unsigned char *out = (unsigned char *)malloc(cap);
    if (!out) return NULL;
    memcpy(out, MAGIC, 9); out[9] = missing;
    out[10] = (unsigned char)n; out[11] = (unsigned char)(n >> 8); out[12] = (unsigned char)(n >> 16); out[13] = (unsigned char)(n >> 24);
    while (i < n) {
        size_t best = 0, bestd = 0, d, maxlen = (n - i < 18) ? n - i : 18;
        size_t maxd = 4096;
        for (d = 1; d <= maxd; d++) {
            size_t k = 0;
            for (; k < maxlen; k++) {
                long hi = (long)i + (long)k - (long)d;                 /* history index relative to data start */
                unsigned char h = (hi < 0) ? ' ' : data[hi];
                if (h != data[i + k]) break;
            }
            if (k > best) { best = k; bestd = d; if (k == maxlen) break; }
        }
        if (ctlbit == 8) { ctlpos = o++; ctl = 0; ctlbit = 0; out[ctlpos] = 0; }
        if (best >= 3) {
            unsigned wp = (unsigned)((4096 - 16 + i) & 4095), pos = (wp - (unsigned)bestd) & 4095;
            out[o++] = (unsigned char)(pos & 0xFF); out[o++] = (unsigned char)(((pos >> 4) & 0xF0) | (unsigned)(best - 3));
            i += best;
        } else {
            ctl |= (unsigned char)(1u << ctlbit); out[o++] = data[i++];
        }
        ctlbit++; out[ctlpos] = ctl;
    }
    *outlen = o; return out;
}

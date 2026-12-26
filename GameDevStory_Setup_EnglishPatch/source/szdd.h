#ifndef SZDD_H
#define SZDD_H
#include <stddef.h>
int szdd_header(const unsigned char *d, size_t n, unsigned char *missing, unsigned long *size);
unsigned char *szdd_decompress(const unsigned char *d, size_t n, size_t *outlen);
unsigned char *szdd_compress(const unsigned char *data, size_t n, unsigned char missing, size_t *outlen);
#endif

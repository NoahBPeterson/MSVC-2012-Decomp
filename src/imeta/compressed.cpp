// build: ltcg /Ob1 /Zc:wchar_t-
#include "imeta.h"

// Not the last function of the file: tools/lib/linked.py ends a linked function where the next one starts, and without a
// next one it takes the cold piece for a part of the main one.
// @ 0x100eedb0 forced 0,1/2,3,5,6,4,7,8
unsigned long CorSigCompressData(unsigned long value, void *out)
{
    unsigned char *p = (unsigned char *)out;
    if (value <= 0x7f) {
        p[0] = (unsigned char)value;
        return 1;
    }
    unsigned long size;
    if (value <= 0x3fff) {
        p[0] = (unsigned char)((value >> 8) | 0x80);
        p[1] = (unsigned char)value;
        size = 2;
    } else if (value <= 0x1fffffff) {
        p[0] = (unsigned char)((value >> 24) | 0xc0);
        p[1] = (unsigned char)(value >> 16);
        p[2] = (unsigned char)(value >> 8);
        p[3] = (unsigned char)value;
        size = 4;
    } else {
        return ~0ul;
    }
    return size;
}

// The linked decoder does not use the available length.
// @ 0x100eed50 forced 0,1,7,2,3/4,5,6
long CorSigUncompressData(const unsigned char *p, unsigned long, unsigned long *value, unsigned long *size)
{
    long status = 0;
    unsigned char first = p[0];
    if (!(first & 0x80)) {
        *value = first;
        *size = 1;
    } else if ((first & 0xc0) == 0x80) {
        *value = ((first & 0x3f) << 8) | p[1];
        *size = 2;
    } else if ((first & 0xe0) == 0xc0) {
        unsigned long n = ((first & 0x1f) << 8) | p[1];
        n = (n << 8) | p[2];
        *value = (n << 8) | p[3];
        *size = 4;
    } else {
        *value = 0;
        *size = 0;
        status = 0x80131192;
    }
    return status;
}

// @ 0x100eed20 forced 0,2,3,1
unsigned long CorSigUncompressData(const unsigned char *p, unsigned long *value)
{
    unsigned long size = 0;
    if (CorSigUncompressData(p, ~0ul, value, &size) < 0) {
        *value = 0;
        return ~0ul;
    }
    return size;
}

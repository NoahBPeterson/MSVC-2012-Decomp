// Integer arithmetic, a sparse switch, intrinsics, and a parameter nobody reads.
#include "program.h"
#include <intrin.h>

unsigned hash(const void *data, size_t size, unsigned seed)
{
    const unsigned char *c = (const unsigned char *)data;
    while (size--) {
        seed ^= *c++;
        seed *= 16777619u;
        seed = _rotl(seed, 5);
    }
    return seed;
}

int classify(int c)
{
    switch (c) {
    case 1: case 2: case 3: return 10;
    case 10: return 11;
    case 11: return 12;
    case 12: return 13;
    case 13: return 14;
    case 14: return 99;
    case 100: return 5;
    case 200: return 6;
    case 250: return 7;
    }
    return c > 150 ? c / 10 : c < 50 ? -c : 0;
}

long long mix(long long a, long long b, int kind, int unused)
{
    if (kind == 3)
        return a * b;
    if (kind == 5)
        return a / (b | 1);
    if (kind == 6)
        return a % (b | 1);
    return (a << kind) ^ (b >> kind);
}

unsigned bits(unsigned long long v)
{
    unsigned long i = 0;
    _BitScanReverse64(&i, v | 1);
    return i + (unsigned)(v / 10 % 7);
}

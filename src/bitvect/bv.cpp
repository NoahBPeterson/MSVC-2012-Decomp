// bitvect.obj: bit-vector queries.

#include "bitvector.h"

// @ 0x101b5ea0 exact
unsigned char FbvAnyCommon(tagBV *a, tagBV *b)
{
    unsigned long n = (a->bitCount + 0x3f) >> 6;
    BitWord *pb = b->words;
    BitWord *pa = a->words;
    unsigned long i = 0;
    while (i < n) {
        if (*pa & *pb)
            return 1;
        pb++;
        pa++;
        i++;
    }
    return 0;
}

// Continue a flat scan in TLS. An empty word advances the cursor, but
// the last word can also contain bits beyond the vector's logical end.
#include "storage.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

extern const BitWord BIT_clear_masks[];
unsigned long BvGetNextSetPos(BitWord);

struct FlatScan {
    tagBV *vector;
    BitWord remaining;
    BitWord *word;
    unsigned index;
    unsigned long bit;

    __forceinline void load(BitWord *current)
    {
        word = current;
        remaining = *word;
    }
};
struct FlatState {
    char pad_0[0xb998];
    FlatScan scan;
};
extern __declspec(thread) FlatState tls_0;

// @ 0x10053d40 forced 0,2,5,8,9,10,11,3,4,6,1,7; copyprop L17#5 off; reg t359 ecx; reg t360 ecx; reg _i$1 edx
unsigned long FbvNext(tagBV *bv)
{
    if (bv) {
        tls_0.scan.vector = bv;
        tls_0.scan.word = bv->words;
        tls_0.scan.index = 0;
        tls_0.scan.remaining = *bv->words;
    }
    while (!tls_0.scan.remaining) {
        ++tls_0.scan.index;
        if (tls_0.scan.index * 64 >= tls_0.scan.vector->bitCount)
            return ~0UL;
        ++tls_0.scan.word;
        _ReadWriteBarrier();
        BitWord *w = tls_0.scan.word;
        _ReadWriteBarrier();
        tls_0.scan.word = w;
        tls_0.scan.remaining = *tls_0.scan.word;
    }
    tls_0.scan.bit = BvGetNextSetPos(tls_0.scan.remaining);
    if (tls_0.scan.bit == ~0UL)
        return ~0UL;
    _ReadWriteBarrier();
    tls_0.scan.bit += tls_0.scan.index * 64;
    _ReadWriteBarrier();
    if (tls_0.scan.bit >= tls_0.scan.vector->bitCount)
        return ~0UL;
    _ReadWriteBarrier();
    unsigned long i = tls_0.scan.bit & 63;
    _ReadWriteBarrier();
    tls_0.scan.remaining &= BIT_clear_masks[i];
    return tls_0.scan.bit;
}

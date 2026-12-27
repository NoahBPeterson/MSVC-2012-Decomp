// Continue a flat scan in TLS. An empty word advances the cursor, but
// the last word can also contain bits beyond the vector's logical end.
#include "storage.h"
#include <intrin.h>
#include "context.h"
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

// @ 0x10053d40 forced 0,2,5,8,9,10,11,3,4,6,1,7; copyprop L17#5 off; reg t359 ecx; reg t360 ecx; reg _i$1 edx
unsigned long FbvNext(tagBV *bv)
{
    if (bv) {
        (*(FlatScan *)tlsContext.flatScan).vector = bv;
        (*(FlatScan *)tlsContext.flatScan).word = bv->words;
        (*(FlatScan *)tlsContext.flatScan).index = 0;
        (*(FlatScan *)tlsContext.flatScan).remaining = *bv->words;
    }
    while (!(*(FlatScan *)tlsContext.flatScan).remaining) {
        ++(*(FlatScan *)tlsContext.flatScan).index;
        if ((*(FlatScan *)tlsContext.flatScan).index * 64 >= (*(FlatScan *)tlsContext.flatScan).vector->bitCount)
            return ~0UL;
        ++(*(FlatScan *)tlsContext.flatScan).word;
        _ReadWriteBarrier();
        BitWord *w = (*(FlatScan *)tlsContext.flatScan).word;
        _ReadWriteBarrier();
        (*(FlatScan *)tlsContext.flatScan).word = w;
        (*(FlatScan *)tlsContext.flatScan).remaining = *(*(FlatScan *)tlsContext.flatScan).word;
    }
    (*(FlatScan *)tlsContext.flatScan).bit = BvGetNextSetPos((*(FlatScan *)tlsContext.flatScan).remaining);
    if ((*(FlatScan *)tlsContext.flatScan).bit == ~0UL)
        return ~0UL;
    _ReadWriteBarrier();
    (*(FlatScan *)tlsContext.flatScan).bit += (*(FlatScan *)tlsContext.flatScan).index * 64;
    _ReadWriteBarrier();
    if ((*(FlatScan *)tlsContext.flatScan).bit >= (*(FlatScan *)tlsContext.flatScan).vector->bitCount)
        return ~0UL;
    _ReadWriteBarrier();
    unsigned long i = (*(FlatScan *)tlsContext.flatScan).bit & 63;
    _ReadWriteBarrier();
    (*(FlatScan *)tlsContext.flatScan).remaining &= BIT_clear_masks[i];
    return (*(FlatScan *)tlsContext.flatScan).bit;
}

// build: /O2
// Availability relative to the first requested tuple. Both endpoints are included.
#include <string.h>
#include "accessors.h"

CHECKED_READ(next)

#pragma intrinsic(memset)

struct tagSYM;
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next, *prev;
    unsigned start, end;
};
typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
struct tagBV { BitWord *words; };
void FbvZeroAll(tagBV *);
tagNCOLTUPRGN *NColFindFirstOverlappingAvailRegion(tagSYM *, unsigned, unsigned);

// @ 0x100c8ef0 forced counts entry=10000 fill L4#1=60/40 L7#1=90/10 L9#1=10/90 L11#1=95/5 L15#1=90/10 L21#1=20/80 L30#1=10/90 L37#1=90/10; reg t254 edx; reg t243 edx; reg _right$1#2 ebx; reg _right$2#2 edi; prio _r$1 18; prio _count$1 22
void NColGetPhysregAvail(tagBV *avail, tagSYM *reg, unsigned first, unsigned last)
{
    FbvZeroAll(avail);
    tagNCOLTUPRGN *r = NColFindFirstOverlappingAvailRegion(reg, first, last);
    if (!r)
        return;
    do {
        if (r->start > last)
            break;
        if (r->end >= first) {
            unsigned lo = r->start;
            if (first > lo)
                lo = first;
            lo -= first;
            unsigned hi = r->end;
            if (last < hi)
                hi = last;
            hi -= first;
            unsigned count = hi - lo + 1;
            BitWord *word = avail->words + (lo >> 6);
            unsigned startBit = lo & 63;
            if ((lo >> 6) == (hi >> 6)) {
                BitWord right = BIT_masks[hi & 63];
                *word |= ~(BIT_masks[startBit] - 1) & (right | (right - 1));
            } else {
                *word++ |= ~(BIT_masks[startBit] - 1);
                count -= 64 - startBit;
                unsigned bytes = (count >> 6) * sizeof(BitWord);
                memset(word, 0xff, bytes);
                word += count >> 6;
                if (count & 63) {
                    BitWord right = BIT_masks[hi & 63];
                    *word |= right | (right - 1);
                }
            }
        }
        r = Read_next(r);
    } while (r);
}

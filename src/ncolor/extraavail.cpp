// Reverse NColAddToAvails for every register alias whose range was detached.
#include "context.h"
enum { NUM_REGS = 0x16c };
struct tagSYM {
    char pad_0[0x20];
    unsigned number;
};
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next, *prev;
    unsigned start, end;
};
struct tagNCOLPHYSREGAVAILS {
    tagNCOLPHYSREGAVAILS *next;
    tagNCOLTUPRGN *range;
    tagSYM *reg;
};
tagNCOLTUPRGN *NColFindFirstOverlappingAvailRegion(tagSYM *, unsigned, unsigned);

// @ 0x10069f20 forced 0,14,1,2,3,4,5,6,7,8,9,11,12,13,10
void NColRestoreExtraPhysAvail()
{
    for (tagNCOLPHYSREGAVAILS *item = tlsContext.extraRegs; item; item = item->next) {
        tagSYM *reg = item->reg;
        tagNCOLTUPRGN *saved = item->range;
        unsigned first = saved->start;
        unsigned last = saved->end;
        tagNCOLTUPRGN *r = NColFindFirstOverlappingAvailRegion(reg, first, last);
        if (!r)
            continue;

        if (r->start <= first) {
            if (r->end >= last) {
                saved->end = r->end;
                r->end = first;
                saved->start = last;
                saved->next = r->next;
                saved->prev = r;
                r->next->prev = saved;
                r->next = saved;
                unsigned b = tlsContext.blockOf[last] + 1;
                unsigned index = reg->number;
                for (; b < tlsContext.tls_f690; ++b) {
                    // Naming the slot keeps the original base and index order in both accesses.
                    unsigned slot = b * NUM_REGS + index;
                    if (tlsContext.avail[slot] != r)
                        break;
                    tlsContext.avail[slot] = saved;
                }
            } else {
                r->end = first;
            }
        } else {
            r->start = last;
        }
    }
    tlsContext.extraRegs = 0;
}

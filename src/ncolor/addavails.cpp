// Detach the range following the one at first and redirect the affected block entries.
#include "context.h"
enum { NUM_REGS = 0x16c };
struct tagSYM {
    char pad_0[0xc];
    tagSYM *widest, *next;
    char pad_14[0xc];
    unsigned number;
    int size, offset;
    char pad_2c[0x38];
};

// The list already restricts both symbols to the same register family.
static __forceinline bool overlaps(tagSYM *a, tagSYM *b)
{
    return a == b || (a->offset < b->offset + b->size && b->offset < a->offset + a->size);
}

struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next, *prev;
    unsigned start, end;
};
char *getmem(unsigned, unsigned);
struct tagNCOLPHYSREGAVAILS {
    tagNCOLPHYSREGAVAILS *next;
    tagNCOLTUPRGN *range;
    tagSYM *reg;
};
tagNCOLTUPRGN *NColFindFirstOverlappingAvailRegion(tagSYM *, unsigned, unsigned);

// @ 0x100c7470 exact
tagNCOLPHYSREGAVAILS *NColAddToAvails(unsigned first, unsigned last, tagSYM *reg,
                                     tagNCOLPHYSREGAVAILS *avails)
{
    tagSYM *alias = reg->widest;
    for (; alias; alias = alias->next) {
        if (!overlaps(alias, reg))
            continue;
        tagNCOLTUPRGN *prev = NColFindFirstOverlappingAvailRegion(alias, first, first);
        tagNCOLTUPRGN *r = prev->next;
        prev->end = r->end;
        r->start = first;
        r->end = last;
        prev->next = r->next;
        r->next->prev = prev;
        tagNCOLPHYSREGAVAILS *item = (tagNCOLPHYSREGAVAILS *)getmem(8, sizeof(tagNCOLPHYSREGAVAILS));
        item->range = r;
        item->next = avails;
        item->reg = alias;
        unsigned index = alias->number;
        for (unsigned b = tlsContext.blockOf[last] + 1; b < tlsContext.tls_f690; ++b) {
            if (tlsContext.avail[b * NUM_REGS + index] != r)
                break;
            tlsContext.avail[b * NUM_REGS + index] = prev;
        }
        avails = item;
    }
    return avails;
}

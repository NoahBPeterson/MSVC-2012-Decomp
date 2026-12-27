// Insert an available window into each overlapping register's list.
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

// @ 0x100c6d40 forced 0,11,12,13,14,15,16,1,2,3,4,6,8,9,10,17,7,5
void NColAddWindowToRegAvail(tagSYM *reg, unsigned first, unsigned last)
{
    unsigned block = tlsContext.blockOf[first];
    for (tagSYM *alias = reg->widest; alias; alias = alias->next) {
        if (!overlaps(reg, alias))
            continue;
        unsigned index = alias->number;
        tagNCOLTUPRGN *prev = tlsContext.avail[block * NUM_REGS + index];
        if (prev->end == first) {
            prev->end = last;
            continue;
        }
        tagNCOLTUPRGN *next = prev->next;
        while (next->start < last) {
            prev = next;
            next = next->next;
        }
        tagNCOLTUPRGN *r = (tagNCOLTUPRGN *)getmem(8, sizeof(tagNCOLTUPRGN));
        r->start = first;
        r->end = last;
        r->prev = prev;
        prev->next = r;
        r->next = next;
        next->prev = r;
        unsigned stop = tlsContext.blockOf[next->start];
        for (unsigned b = block + 1; b <= stop; ++b)
            tlsContext.avail[b * NUM_REGS + index] = r;
    }
}

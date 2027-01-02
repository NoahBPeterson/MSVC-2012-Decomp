#include "symbol.h"

struct tagBV;
unsigned char SbvTestBit(tagBV *, unsigned long);
// The first position past the symbol.
static __forceinline int SymEnd(const tagSYM *sym)
{
    return sym->offset + sym->size;
}

// @ 0x10180cf0 forced 0,2,3,11,12,13,16,17,18,4,5,6,1/7,8,14,9,10,15; spill t179
tagSYM *PtInlGetEnclosingSym(tagBV *bits, tagSYM *sym)
{
    if (SbvTestBit(bits, sym->number))
        return sym;
    for (tagSYM *p = sym->root; p; p = p->next) {
        if (sym == p)
            continue;
        int offset = sym->offset;
        if (offset <= p->offset && offset + sym->size >= SymEnd(p))
            continue;
        if (SbvTestBit(bits, p->number)) {
            if (p->offset <= offset && SymEnd(p) >= offset + sym->size)
                return p;
            if (offset < SymEnd(p) && p->offset < offset + sym->size)
                return sym->root;
        }
    }
    return sym;
}

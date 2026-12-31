// Whether any part of a symbol is live, counting the parts that overlap it.
#include "symbol.h"
class Tuple;

struct tagBV;
unsigned char SbvTestBit(tagBV *, unsigned long);
// @ 0x1015ccc0 forced 0,2,3,4,8,9,19,20,21,5,6,7~,1,10,11,12,16,17,18,13,14,15; reg t249 edx
int GoptEquivClassIsLive(tagSYM *sym, tagBV *live, tagBV *killed)
{
    if (SbvTestBit(live, sym->number))
        return 1;
    tagSYM *first = sym->owner_sym;
    tagSYM *part;
    for (part = first; part; part = part->next)
        if (part != sym && part->offset < sym->size + sym->offset && sym->offset < part->size + part->offset
            && SbvTestBit(live, part->number))
            break;
    if (!part)
        return 0;
    int size = first->size;
    if (size <= 0x20) {
        unsigned mask = ~0u;
        for (; first; first = first->next)
            if (SbvTestBit(killed, first->number)) {
                for (int i = first->offset; i < first->size + first->offset; i++)
                    mask &= ~(1 << i);
            }
        if (!(mask & ((1 << size) - 1)))
            return 0;
    }
    return 1;
}

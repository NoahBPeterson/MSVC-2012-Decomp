// The flags of the symbols at an address whose ranges lie inside a symbol's range. (symbits.cpp has the function
// open: with unsigned fields and the two tests in one condition the build rotates the loop. With signed fields
// and the shortcut of its own, the build has the original's blocks and proves with its block order.)
#include "symbol.h"

// What the function reads of a symbol.

// The flags of the symbols at `sym`'s address whose range overlaps `sym`'s, `sym`'s own flags included.
// @ 0x1017a780 forced 0,6,1,2,3,5,4,7
unsigned NColDdsGetSymBits(tagSYM *sym)
{
    unsigned bits = 0;
    for (tagSYM *s = sym->base; s; s = (tagSYM *)s->field_10) {
        if (s == sym || (s->offset < sym->size + sym->offset &&
                         sym->offset < s->size + s->offset))
            bits |= (unsigned)s->field_3c;
    }
    return bits;
}

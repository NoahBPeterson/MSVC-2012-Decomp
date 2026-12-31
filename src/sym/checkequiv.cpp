#include "symbol.h"

// 1 when `offset` past this symbol is not in front of the symbol it is equivalent to.
// @ 0x101b2230 forced 0,2,3,1
unsigned char SymCheckEquiv(tagSYM *sym, long offset)
{
    if (sym->flags_a & 0x40)
        return 0;
    return sym->offset + offset >= sym->root->offset;
}

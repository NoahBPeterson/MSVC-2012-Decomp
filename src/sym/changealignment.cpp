// sym.obj: a new alignment for a symbol and every symbol linked after it.
#include "symbol.h"


// The alignment is the widest power of two that divides both the size and the offset's distance from the
// offset of the symbol it counts from.
// @ 0x10117090 exact
void SymChangeAlignment(tagSYM *sym, unsigned char align)
{
    unsigned char shift = align - 1;
    unsigned size = (unsigned)((unsigned __int64)1 << shift);
    do {
        int bits = 0;
        unsigned value = (unsigned)(sym->offset - sym->base->offset) | size;
        for (unsigned bit = (value & ~(value - 1)) >> 1; bit; bit >>= 1)
            bits++;
        sym->alignment = bits + 1;
        sym = sym->next;
    } while (sym);
}

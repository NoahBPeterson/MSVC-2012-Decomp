// Raising the alignment of a symbol of the front end and of the symbols the back end made for it.
#include "fesymbol.h"

struct tagSYM {
    char field_0[0xb];
    unsigned char field_b_0 : 4;
    unsigned char alignmentChanged : 1;  // 0x0b, bit 4
    unsigned char field_b_5 : 3;
    tagSYM *base;                        // 0x0c: what the symbol's offset counts from
    tagSYM *next;                        // 0x10: the next symbol that shares the storage
    char field_14[0x28 - 0x14];
    int offset;                          // 0x28
    char field_2c[4];
    unsigned char align;                 // 0x30: the alignment as a power of two, plus one
};


tagSYM *SSGetBESym(tagSYMBOL *);

static __forceinline unsigned char Log2(unsigned value)
{
    int bits = 0;
    while (value >>= 1)
        bits++;
    return bits;
}

// The next symbol of the list. The reference and the __assume are invented: they keep the value apart for one more name
// at the end of the loop, and the count of bits then stays in bl.
static __forceinline tagSYM *NextOf(tagSYM *sym)
{
    tagSYM *&next = sym->next;
    __assume(&next != 0);
    return next;
}

static __forceinline void SetAlignment(tagSYM *sym, unsigned char align)
{
    sym->align = align;
    sym->alignmentChanged = 1;
}

static __forceinline void SetAlignment(tagSYMBOL *symbol, unsigned char align)
{
    symbol->hasAlignment = 1;
    symbol->align_40 = align;
}

static __forceinline unsigned AlignmentOf(tagSYMBOL *symbol)
{
    unsigned align = symbol->align_40;
    __assume(symbol != 0);
    return align;
}

// @ 0x101c5c50 exact
void ChangeSymbolAlignment(tagSYMBOL *symbol, unsigned align)
{
    if (AlignmentOf(symbol) >= Log2(align))
        return;
    SetAlignment(symbol, Log2(align));
    tagSYM *sym = SSGetBESym(symbol);
    if (!sym)
        return;
    SetAlignment(sym, Log2(align) + 1);
    do {
        sym->alignmentChanged = 1;
        unsigned value = (unsigned)(sym->offset - sym->base->offset) | align;
        sym->align = Log2(value & ~(value - 1)) + 1;
        sym = NextOf(sym);
    } while (sym);
}

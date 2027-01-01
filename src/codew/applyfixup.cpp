// Applies a COFF relocation fixup for a WVM operand tuple.
#include "fesymbol.h"
#include "accessors.h"


struct tagSYM {
    char pad_00[0x04];
    tagSYMBOL *symbol;     // 0x04
};

struct tagREF {
    char pad_00[0x0c];
    tagSYM *sym;           // 0x0c
};

class Tuple {
public:
    char pad_00[0x0c];
    unsigned char kind;    // 0x0c
    char pad_0d[0x17];
    tagREF *ref;           // 0x24
    char pad_28[0x04];
    tagREF *field_2c;      // 0x2c: read like ref for kinds 5 and 6
};

struct DATABUF {
    void Fixup(unsigned long off, tagSYMBOL *sym, unsigned short type);
};

// The mask in a local, returned by value, keeps the full-width `and eax, 0x60` of the original (docs/codegen.md).
static __forceinline int fixupMemRefKindMask(unsigned kind)
{
    int mask = (1u << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

// The accessor (accessors.h) keeps the original's second read and second test of field_2c.
CHECKED_READ(field_2c)

static __forceinline tagSYMBOL *symbolOfRef(tagREF *ref)
{
    tagSYMBOL *symbol = 0;
    if (ref)
        symbol = ref->sym->symbol;
    return symbol;
}

// @ 0x100c4560 forced 0,4,6,3,7,8,9,10,5/1,2
void __fastcall WvmCoApplyFixup(Tuple *t, long off, DATABUF *buf)
{
    tagSYMBOL *sym;
    if (fixupMemRefKindMask(t->kind)) {
        if (!Read_field_2c(t))
            return;
        sym = symbolOfRef(Read_field_2c(t));
    } else if (t->kind == 4) {
        sym = (tagSYMBOL *)t->ref;
    } else {
        sym = t->ref->sym->symbol;
    }
    if (!sym)
        return;
    unsigned short type = (sym->flags & 0x200000) ? 13 : 3;
    buf->Fixup((unsigned long)off, sym, type);
}

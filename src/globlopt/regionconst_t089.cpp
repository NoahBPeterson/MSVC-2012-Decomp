// Test a leaf against the region definitions and the constant symbol set.
#include "bitvector.h"
#include "tuple.h"
#include "context.h"

extern const unsigned __int64 BIT_masks[];

struct RegionSym {
    char field_0[8];
    unsigned char kind;
    char field_9[0x18 - 9];
    unsigned field_18;
    unsigned field_1c;
    unsigned bit;
    char field_24[0x3a - 0x24];
    unsigned char flags;
};

unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);

static __forceinline tagSBV *FindWord(tagBV *bv, unsigned key)
{
    for (tagSBV *node = bv->head; node; node = node->next) {
        if (node->firstBit >= key) {
            if (node->firstBit == key)
                return node;
            return 0;
        }
    }
    return 0;
}

// @ 0x10111530 forced 0,2,3,4,5,6,9,7,8,11,12,14,15,19,20,21,1,16,17,18,10,13
unsigned char __fastcall LoptIsRegionConstant(Tuple *t)
{
    unsigned kind = 1u << t->kind;
    if (kind & 0x180)
        return 1;
    if (kind & 0x18)
        return 1;
    if (t->kind == 2) {
        RegionSym *sym = (RegionSym *)t->sym;
        if (sym->flags & 2)
            return 1;
        if (!sym->field_18) {
            tagSBV *node = FindWord(tlsContext.tls_de14, sym->bit & ~63u);
            if (!node || !(BIT_masks[sym->bit & 63] & node->bits)) {
                if (sym->kind != 3 || SbvTestBit(tlsContext.headerSet, sym->bit))
                    return 1;
            }
        }
    }
    return 0;
}

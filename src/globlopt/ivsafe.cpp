// An induction candidate must also be marked on its symbol or in the safe set.
#include "bitvector.h"
#include "tuple.h"
#include "context.h"

extern const unsigned __int64 BIT_masks[];

struct IVSafeSym {
    char field_0[0x1c];
    unsigned field_1c;
    unsigned bit;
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

// As in LoptIsInductionVariable, returning the mask keeps the AND in the kind test.
static __forceinline int IsSymKind(int kind)
{
    int mask = (1u << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x1010ffa0 forced 0,1,4,2,3,6,7,9,10,11,13,14,15,12~,5,8
unsigned char __fastcall LoptIsInductionVariableSafe(Tuple *t)
{
    if (IsSymKind(t->kind)) {
        IVSafeSym *sym = (IVSafeSym *)t->sym;
        tagSBV *node = FindWord(tlsContext.tls_dd8c, sym->bit & ~63u);
        if (node && (BIT_masks[sym->bit & 63] & node->bits)) {
            if (sym->field_1c || SbvTestBit(tlsContext.tls_de18, sym->bit))
                return 1;
        }
    }
    return 0;
}

// An induction candidate must also be marked on its symbol or in the safe set.
#include "tuple.h"

extern const unsigned __int64 BIT_masks[];

struct IVSafeSym {
    char field_0[0x1c];
    unsigned field_1c;
    unsigned bit;
};

#pragma pack(push, 4)
struct IVNode {
    unsigned key;
    unsigned __int64 bits;
    IVNode *next;
};
#pragma pack(pop)

struct tagBV { IVNode *head; };
extern __declspec(thread) tagBV *tls_dd8c;
extern __declspec(thread) tagBV *tls_de18;
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);

static __forceinline IVNode *FindWord(tagBV *bv, unsigned key)
{
    for (IVNode *node = bv->head; node; node = node->next) {
        if (node->key >= key) {
            if (node->key == key)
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

// @ 0x1010ffa0 open 83% layout: the build rotates the sparse-vector walk and keeps the safe-set test inline.
unsigned char __fastcall LoptIsInductionVariableSafe(Tuple *t)
{
    if (IsSymKind(t->kind)) {
        IVSafeSym *sym = (IVSafeSym *)t->sym;
        IVNode *node = FindWord(tls_dd8c, sym->bit & ~63u);
        if (node && (BIT_masks[sym->bit & 63] & node->bits)) {
            if (sym->field_1c || SbvTestBit(tls_de18, sym->bit))
                return 1;
        }
    }
    return 0;
}

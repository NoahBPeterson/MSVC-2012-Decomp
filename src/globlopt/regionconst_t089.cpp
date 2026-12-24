// Test a leaf against the region definitions and the constant symbol set.
#include "tuple.h"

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

#pragma pack(push, 4)
struct IVNode {
    unsigned key;
    unsigned __int64 bits;
    IVNode *next;
};
#pragma pack(pop)

struct tagBV { IVNode *head; };
extern __declspec(thread) tagBV *tls_de14;
extern __declspec(thread) tagBV *tls_de28;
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

// @ 0x10111530 open 88% layout: with the register choices and order restored the build still delays saving edi past the kind test and duplicates the early false return.
unsigned char __fastcall LoptIsRegionConstant(Tuple *t)
{
    unsigned kind = 1u << t->kind;
    if (kind & 0x180)
        return 1;
    if (kind & 0x18)
        return 1;
    if (t->kind != 2)
        return 0;
    RegionSym *sym = (RegionSym *)t->sym;
    if (!(sym->flags & 2)) {
        if (sym->field_18)
            return 0;
        IVNode *node = FindWord(tls_de14, sym->bit & ~63u);
        if (node && (BIT_masks[sym->bit & 63] & node->bits))
            return 0;
        if (sym->kind == 3 && !SbvTestBit(tls_de28, sym->bit))
            return 0;
    }
    return 1;
}

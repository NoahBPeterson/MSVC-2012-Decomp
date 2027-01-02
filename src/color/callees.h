// Functions with bodies of their own in other files (bitvect, colormd, regasg, color). They are repeated here, not
// inlined, for the one-file link: the original's code relies on what they leave alone. All of them only read memory,
// and BlockIsPred keeps edx. CmdLoadCost is shortened: for size the original gives a constant 2 (zero), 3 (one that fits
// a sign-extended byte) or 5, not 6.
#pragma once
#include "coloring.h"

struct SparseWord {                                     // a node of a sparse bit vector
    unsigned long firstBit;                             // 0x00
    unsigned long bits[2];                              // 0x04
    SparseWord *next;                                   // 0x0c
};
#include "bit_masks.h"

__declspec(noinline) unsigned char SbvTestBit(tagBV *bv, unsigned long bit)
{
    SparseWord *n = (SparseWord *)bv->head;
    while (n && n->firstBit < (bit & ~63))
        n = n->next;
    if (!n || n->firstBit != (bit & ~63))
        return 0;
    return ((n->bits[0] & BIT_halves[bit & 63][0]) | (n->bits[1] & BIT_halves[bit & 63][1])) != 0;
}

__declspec(noinline) int __fastcall CmdStoreCost(tagSYM *sym)
{
    if (tlsContext.favorSpeed)
        return 2;
    unsigned char k = sym->kind;
    return k == 3 || k == 4 || k == 5 || k == 6 ? 3 : 6;
}

__declspec(noinline) Tuple *__fastcall RegFindInDstList(tagSYM *sym, Tuple *t)
{
    for (Tuple *u = t->dst; u; u = u->next)
        if (u->kind == 1 && u->reg == sym)
            return u;
    return 0;
}

__declspec(noinline) int __fastcall BlockIsPred(tagBLOCK *block, tagBLOCK *pred)
{
    for (tagBLOCKLIST *p = (tagBLOCKLIST *)block->preds; p; p = p->next)
        if (p->block == pred)
            return 1;
    return 0;
}

__declspec(noinline) int __fastcall CmdLoadCost(tagSYM *sym)
{
    if (tlsContext.favorSpeed)
        return sym->kind != SYM_CONST ? 2 : 1;
    unsigned char k = sym->kind;
    return k == 3 || k == 4 || k == 5 || k == 6 ? 3 : 6;
}

__declspec(noinline) int __fastcall UsesNonGlobregRegs(Tuple *t)
{
    for (t = t->src; t; t = t->next)
        if (t->kind == 1 && t->reg->kind != SYM_GLOBREG)
            return 1;
    return 0;
}

// A variable as NoOverlappingEnregisterableSyms sees it: `first` of any of the cells of an aggregate starts the chain.
struct VariableCell {
    TupleType type;                                     // 0x00
    char pad_4[8];                                      // 0x04..0x0b
    VariableCell *first;                                // 0x0c
    VariableCell *next;                                 // 0x10
    char pad_14[0x10];                                  // 0x14..0x23
    int size;                                           // 0x24
    int offset;                                         // 0x28
};
extern const int g_10002820[];                          // by base type: can a register hold it

__declspec(noinline) int __fastcall CanEnregType(const TupleType *type)
{
    return g_10002820[type->BaseType()];
}

__declspec(noinline) int __fastcall NoOverlappingEnregisterableSyms(tagSYM *variable)
{
    VariableCell *sym = (VariableCell *)variable;
    for (VariableCell *p = sym->first; p; p = p->next)
        if (p != sym && p->offset < sym->size + sym->offset && sym->offset < p->size + p->offset &&
            CanEnregType(&p->type))
            return 0;
    return 1;
}

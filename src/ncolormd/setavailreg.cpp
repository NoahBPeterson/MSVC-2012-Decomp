// Add each alias of a physical register to the sparse set for that alias's width.
#include "symbol.h"
#include "bitvector.h"
#include "context.h"
extern const BitWord BIT_masks[];


tagSBV *__fastcall SbvAlloc(tagBV *);

static __forceinline tagSBV *findOrInsert(tagBV *bv, unsigned long reg)
{
    unsigned long first = reg & ~63UL;
    tagSBV **link = &bv->head;
    tagSBV *node;
    while ((node = *link) != 0) {
        if (node->firstBit >= first) {
            if (node->firstBit == first)
                return node;
            break;
        }
        link = &node->next;
    }
    node = SbvAlloc(bv);
    node->firstBit = first;
    node->next = *link;
    *link = node;
    return node;
}

static __forceinline void setRegister(tagBV *bv, unsigned long reg)
{
    tagSBV *node = findOrInsert(bv, reg);
    node->bits |= BIT_masks[reg & 63];
}

// @ 0x100928c0 forced 0,1,7,13,19,22,23,20,21,2,5,6,3,24,26,27,8,11,12,9,10,14,17,18,15,16/4,25; reg number ebx; shrinkwrap off; frame align pad; speed off
void __fastcall NColMdSetAvailReg(unsigned long reg)
{
    for (tagSYM *slot = tlsContext.registers + reg; slot; slot = slot->next) {
        unsigned long number = slot->regnum;
        if (slot->size_u == 8)
            setRegister(tlsContext.registerSets[3], number);
        else if (slot->size_u == 16)
            setRegister(tlsContext.registerSets[2], number);
        else if (slot->size_u == 32)
            setRegister(tlsContext.registerSets[1], number);
        else
            setRegister((*(tagBV * *)tlsContext.registerSets), number);
    }
}

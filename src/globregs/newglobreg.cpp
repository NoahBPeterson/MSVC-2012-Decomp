// Allocate or recycle a symbol and add its bit to the register class's sparse set.
#include "bitvector.h"
#include "context.h"
#include "symbol.h"
extern const int RegClass[];
extern const unsigned __int64 BIT_masks[64];

char *__fastcall getmem(unsigned pool, unsigned size);
tagSBV *__fastcall SbvAlloc(tagBV *set);

// The word that holds `base`, added in front of the first larger one if the set has none.
static __forceinline tagSBV *WordOf(tagBV *set, unsigned base)
{
    tagSBV **link = &set->head;
    tagSBV *block = *link;
    while (block) {
        if (block->firstBit >= base) {
            if (block->firstBit == base)
                return block;
            break;
        }
        link = &block->next;
        block = *link;
    }
    block = SbvAlloc(set);
    block->firstBit = base;
    block->next = *link;
    *link = block;
    return block;
}

static __forceinline void SetBit(tagBV *set, unsigned number)
{
    tagSBV *word = WordOf(set, number & ~63u);
    word->bits |= BIT_masks[number & 63];
}

// @ 0x10188eb0 forced 0,2,4,5,6,9,12,7,8,10,11,3,1; cse L6#5 off; reg _node$1#1 edi; prio _set$1 last
tagSYM *__fastcall GrgNewGlobreg(tagSYM *sym)
{
    if (sym->canonical)
        sym = sym->canonical;
    tagSYM *node;
    if (tlsContext.freeGlobreg != 0) {
        node = tlsContext.freeGlobreg;
        tlsContext.freeGlobreg = node->next_34;
    } else {
        node = (tagSYM *)getmem(0xf, sizeof(tagSYM));
        node->number = tlsContext.counter;
        ++tlsContext.counter;
    }
    node->flags |= 1;
    node->source = sym;
    node->representative = node;
    node->kind = 2;

    unsigned number = node->number;
    tagBV *set = tlsContext.globregsOfClass[RegClass[(sym->type.bits >> 12) & 31]];
    SetBit(set, number);

    unsigned bucket = node->number & 1023;
    node->next_34 = tlsContext.globregs[bucket];
    tlsContext.globregs[bucket] = node;
    return node;
}

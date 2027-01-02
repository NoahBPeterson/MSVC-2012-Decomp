#include "search_types.h"
unsigned char SbvTestBit(tagBV *, unsigned long);

static unsigned IsMemRef(const Tuple *t)
{
    return (1u << t->kind) & 0x60;
}

__forceinline bool overlaps(tagSYM *a, tagSYM *b)
{
    return a == b || (a->offset < b->offset + b->size && b->offset < a->offset + a->size);
}

// @ 0x100dea50 forced 0,11,1,2,3,10,4,12,8,9,5,6,7
Tuple *Tuple::FindDstRegInterf(Tuple *instr, tagSYM *sym)
{
    tagSYM *base = sym->base;
    Tuple *p;
    for (p = instr->dst; p; p = p->next) {
        if (p->kind == 1) {
            tagSYM *reg = p->reg;
            if (reg && reg->base == base && overlaps(reg, sym))
                break;
        } else if (p->kind == 10 && SbvTestBit(p->regs, base->number)) {
            break;
        }
    }
    return p;
}

// @ 0x100b2980 forced 0,10,1,2,3,7,9,4,11,5,6/8
Tuple *Tuple::FindSrcRegInterf(Tuple *instr, tagSYM *sym)
{
    tagSYM *base = sym->base;
    Tuple *p;
    for (p = instr->src; p; p = p->next) {
        if (p->kind == 1 && p->reg && p->reg->base == base && overlaps(p->reg, sym))
            break;
        if (p->kind == 10 && SbvTestBit(p->regs, base->number))
            break;
    }
    return p;
}

// @ 0x100995a0 forced 0,5,6,1,2,7,14,3,4,8,9,10,13,11,12
Tuple *Tuple::FindMemRef(Tuple *instr, Tuple *leaf, Tuple **head)
{
    Tuple *first = instr->src;
    for (Tuple *p = first; p; p = p->next) {
        if (IsMemRef(p) && (p->src == leaf || p->dst == leaf)) {
            *head = instr->src;
            return p;
        }
    }
    // The register must occur in a memory reference on one of the two lists.
    first = instr->dst;
    for (Tuple *p = first; ; p = p->next) {
        if (IsMemRef(p) && (p->src == leaf || p->dst == leaf)) {
            *head = instr->dst;
            return p;
        }
    }
}

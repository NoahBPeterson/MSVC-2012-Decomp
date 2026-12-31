#include "symbol.h"
#include "tuple.h"
struct tagPAS {
    tagPAS *next;
    tagSYM *sym;
};
tagPAS *ItfGetPas(unsigned);

unsigned NColDdsGetSymBits(tagSYM *);

// The list walk inlines the same overlap check as ddsflags.cpp.
__forceinline unsigned overlappingBits(tagSYM *sym)
{
    unsigned bits = 0;
    for (tagSYM *s = sym->root; s; s = s->next) {
        if (s == sym || (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset))
            bits |= s->bit_3c;
    }
    return bits;
}

// @ 0x1017a6c0 forced 0,2,3,4,5,7,8,9,10,14,21,15,18,20,22,23,24,25,26,27,28,16,17~,11,13,1,6,19,12
unsigned NColDdsGetLeafBits(Tuple *leaf, int)
{
    if (leaf->kind == 2)
        return NColDdsGetSymBits(leaf->sym);
    if (leaf->kind != 6 && leaf->kind != KIND_PAS)
        return 0;
    unsigned bits = 0;
    tagPAS *p = ItfGetPas(leaf->kind == KIND_PAS ? leaf->field_24 : leaf->field_28);
    tagPAS *outer = 0;
    while (p) {
        tagSYM *sym = p->sym;
        if (sym->kind == 12) {
            outer = p;
            p = sym->members;
            if (!p) {
                p = outer->next;
                continue;
            }
            sym = p->sym;
        }
        bits |= overlappingBits(sym);
        p = p->next;
        if (!p && outer) {
            p = outer->next;
            outer = 0;
        }
    }
    return bits;
}

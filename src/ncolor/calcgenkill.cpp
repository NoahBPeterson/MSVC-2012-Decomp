// build: ltcg
// Scan each block backwards. A write removes the leaf's later uses from live-in.
#include "tuple.h"

struct tagBLOCK {
    tagBLOCK *next;
    char pad_4[0x18];
    Tuple *first, *last;
    char pad_24[0xc];
    unsigned gen, kill;
};
struct FlowGraph { tagBLOCK *blocks; };
struct tagFUNC {
    char pad_0[8];
    FlowGraph *graph;
};

// Keep the leaf_bits.cpp implementation visible to LTCG so it can omit
// the unused write/read parameter at both calls.
struct tagPAS {
    tagPAS *next;
    tagSYM *sym;
};
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    tagSYM *root;
    tagSYM *next;
    char field_14[0x10];
    int size;
    int offset;
    char field_2c[0xc];
    tagPAS *members;
    unsigned bits;
};
tagPAS *ItfGetPas(unsigned);

unsigned NColDdsGetSymBits(tagSYM *);

// The list walk inlines the same overlap check as ddsflags.cpp.
__forceinline unsigned overlappingBits(tagSYM *sym)
{
    unsigned bits = 0;
    for (tagSYM *s = sym->root; s; s = s->next) {
        if (s == sym || (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset))
            bits |= s->bits;
    }
    return bits;
}

__declspec(noinline) unsigned NColDdsGetLeafBits(Tuple *leaf, int)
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

// @ 0x1017a600 exact
void NColDdsCalcGenKill(tagFUNC *func)
{
    for (tagBLOCK *block = func->graph->blocks; block; block = block->next) {
        unsigned kill = 0;
        unsigned gen = 0;
        Tuple *t = block->last->prev;
        Tuple *first = block->first;
        for (; t != first; t = t->prev) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            for (Tuple *dst = t->dst; dst; dst = dst->next) {
                unsigned bits = NColDdsGetLeafBits(dst, 1);
                kill |= bits;
                gen &= ~bits;
            }
            for (Tuple *src = t->src; src; src = src->next)
                gen |= NColDdsGetLeafBits(src, 0);
        }
        block->gen = gen;
        block->kill = kill;
    }
}

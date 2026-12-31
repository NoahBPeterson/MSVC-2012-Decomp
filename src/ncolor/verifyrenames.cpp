#include "symbol.h"
#include "tuple.h"

struct tagBLOCK {
    tagBLOCK *next;
    char pad_4[0x18];
    Tuple *first, *last;
    char pad_24[0xc];
    unsigned gen, kill;
    unsigned field_38, liveOut;
};
struct FlowGraph { tagBLOCK *blocks; };
struct tagFUNC {
    char pad_0[8];
    FlowGraph *graph;
};

unsigned NColDdsGetLeafBits(Tuple *, int);

struct tagPAS {
    tagPAS *next;
    tagSYM *sym;
};
tagPAS *ItfGetPas(unsigned);
int NColDdsIsSafeKill(Tuple *, Tuple *);
void NColDdsDeleteCand(tagSYM *);
int NColDdsRemaining();

// The original tests the union of masks, even for disjoint sets.
static __forceinline void deleteChain(tagSYM *s, unsigned bits)
{
    for (; s; s = s->next)
        if (s->bit_3c | bits)
            NColDdsDeleteCand(s);
}

// @ 0x1017a490 forced 0,47,48,1,46,2,3,40,4,39,41,42,43,44,45,5,6,7,8,9,10,11,12,13,14,15,16,17,38,49,19,21,22,23,27,28,29,30,31,32,33,34,35,36,37,24,26,18,20,25; conv ?NColDdsGetLeafBits@@YIIPAVTuple@@H@Z dead=1; frame align pad; prio _t$1 12
void NColDdsVerifyLegalRenames(tagFUNC *func)
{
    for (tagBLOCK *block = func->graph->blocks; block; block = block->next) {
        unsigned live = block->liveOut;
        for (Tuple *t = block->last->prev; t != block->first; t = t->prev) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            for (Tuple *dst = t->dst; dst; dst = dst->next) {
                unsigned bits = NColDdsGetLeafBits(dst, 1);
                if (!(live & bits))
                    continue;
                live &= ~bits;
                if (dst->kind == 2 && dst->sym->field_44 && t->dst == dst)
                    continue;
                if (t->prev && NColDdsIsSafeKill(t, t->prev))
                    continue;

                if (dst->kind == KIND_PAS || dst->kind == 6) {
                    tagPAS *p = ItfGetPas(dst->kind == KIND_PAS ? dst->field_24 : dst->field_28);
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
                        deleteChain(sym, bits);
                        p = p->next;
                        if (!p && outer) {
                            p = outer->next;
                            outer = 0;
                        }
                    }
                } else {
                    deleteChain(dst->sym->root, bits);
                }
                if (!NColDdsRemaining())
                    return;
            }
            for (Tuple *src = t->src; src; src = src->next)
                live |= NColDdsGetLeafBits(src, 0);
        }
    }
}

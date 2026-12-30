// build: ltcg
// Gather the register masks that limit which saves can be shrink-wrapped.
#include "bitvector.h"
#include "tuple.h"

struct tagARC {
    tagARC *next;
    tagARC *nextPred;
    tagBLOCK *source;
    tagBLOCK *target;
};

struct tagLOOP {
    char field_0[8];
    tagLOOP *parent;
    char field_c[8];
    tagBLOCK *header;
};

extern const BitWord BIT_masks[];

struct tagBLOCK {
    tagBLOCK *next;
    char field_4[8];
    tagARC *succs;
    char field_10[0xc];
    Tuple *first;
    Tuple *last;
    long gen;
    char field_28[0x78];
    tagBV *postDominators;
    char field_a4[8];
    tagLOOP *loop;
    char field_b0[8];
    unsigned long number;
};

struct FlowGraph {
    tagBLOCK *first;
};
struct tagFUNC {
    char field_0[8];
    FlowGraph *flow;
};

tagBLOCK **MscBuildIDomTree(tagFUNC *);
void MdmAddToGenSet(Tuple *, tagBLOCK *);
unsigned char FbvTestBit(tagBV *, unsigned long);

// @ 0x1006bc20 forced 0,1,14,3,4,10,11,22,23,12,13,5,6,7,8,9,15,16,17,18,27,28,19,20,21,2,24,26,25~; frame align pad; counts entry=1000 fill bi@13.0=0:0:0 bi@25.0=0:0:0 bi@41.0=0:0:0; speed off
int MscSWGatherLiveness(tagFUNC *func, Tuple *start, long mask)
{
    tagBLOCK **idom = MscBuildIDomTree(func);
    long all = 0;
    for (tagBLOCK *block = func->flow->first; block; block = block->next) {
        Tuple *t = block->number == 1 ? start : block->first->next;
        for (; t != block->last->prev->next; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            MdmAddToGenSet(t, block);
            // The instruction also runs on every path from such a dominator.
            for (tagBLOCK *d = idom[block->number]; d->number; d = idom[d->number]) {
                unsigned long bit = block->number;
                if (!(d->postDominators->words[bit >> 6] & BIT_masks[bit & 63]))
                    break;
                MdmAddToGenSet(t, d);
            }
            if (t->kind == 0x13) {
                for (tagARC *edge = block->succs; edge; edge = edge->next)
                    MdmAddToGenSet(t, edge->target);
            }
        }
        block->gen &= mask;
        all |= block->gen;
        if (block->loop) {
            for (tagLOOP *loop = block->loop->parent; loop; loop = loop->parent) {
                tagBLOCK *header = loop->header;
                header->gen |= block->gen;
                for (tagBLOCK *d = idom[header->number]; d->number; d = idom[d->number]) {
                    if (!FbvTestBit(d->postDominators, header->number))
                        break;
                    d->gen |= header->gen;
                }
            }
        }
    }
    return func->flow->first->next->gen != all;
}

// build: ltcg
// Gather the register masks that limit which saves can be shrink-wrapped.
#include "block.h"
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
        Tuple *t = block->number_u == 1 ? start : block->first->next;
        for (; t != block->last->prev->next; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            MdmAddToGenSet(t, block);
            // The instruction also runs on every path from such a dominator.
            for (tagBLOCK *d = idom[block->number_u]; d->number_u; d = idom[d->number_u]) {
                unsigned long bit = block->number_u;
                if (!(d->postDominators->words[bit >> 6] & BIT_masks[bit & 63]))
                    break;
                MdmAddToGenSet(t, d);
            }
            if (t->kind == 0x13) {
                for (tagARC *edge = block->succs; edge; edge = edge->next)
                    MdmAddToGenSet(t, edge->target);
            }
        }
        block->gen_24 &= mask;
        all |= block->gen_24;
        if (block->loop) {
            for (tagLOOP *loop = block->loop->parent; loop; loop = loop->parent) {
                tagBLOCK *header = loop->header;
                header->gen_24 |= block->gen_24;
                for (tagBLOCK *d = idom[header->number_u]; d->number_u; d = idom[d->number_u]) {
                    if (!FbvTestBit(d->postDominators, header->number_u))
                        break;
                    d->gen_24 |= header->gen_24;
                }
            }
        }
    }
    return func->flow->first->next->gen_24 != all;
}

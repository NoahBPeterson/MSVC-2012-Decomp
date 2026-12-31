// Gen and kill come from the backwards scan in calcgenkill.cpp.
#include "block.h"
struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *source;
    tagBLOCK *target;
};


struct FlowGraph {
    tagBLOCK *first, *last;
};

struct tagFUNC {
    char pad_0[8];
    FlowGraph *graph;
};

// Propagate backwards until both live sets stabilize. A successor contributes
// its live-in bits to this block's live-out, even when the block kills them.
// @ 0x1017af90 forced 0,1,2,3,4,5,6,7,8,10,11,12,9
void __fastcall NColDdsPropagateLiveness(tagFUNC *func)
{
    FlowGraph *g = func->graph;
    for (tagBLOCK *block = g->last; block; block = block->prev) {
        unsigned gen = block->gen_30_u;
        block->liveOut_3c = 0;
        block->liveIn_38 = gen;
    }
    int changed;
    do {
        changed = 0;
        for (tagBLOCK *block = func->graph->last; block; block = block->prev) {
            unsigned out = 0;
            for (tagARC *edge = block->succ; edge; edge = edge->nextOut)
                out |= edge->target->liveIn_38;
            unsigned in = (out & ~block->kill_u) | block->liveIn_38;
            if (in == block->liveIn_38 && out == block->liveOut_3c)
                continue;
            block->liveOut_3c = out;
            block->liveIn_38 = in;
            changed = 1;
        }
    } while (changed == 1);
}

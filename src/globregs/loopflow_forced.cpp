// Flow checks of loops in the global-register pass.
#include "loop.h"

struct FlowBlock;

// A link in a block's list of arcs: the next link at +0, the block it reaches at +0xc.
struct FlowLink {
    FlowLink *next;                             // 0x0
    char pad_4[8];
    FlowBlock *block;                           // 0xc
};
struct FlowBlock {
    char pad_0[0xc];
    FlowLink *arcs;                             // 0xc
    char pad_10[0x9c];
    tagLOOP *loop;                              // 0xac
    char pad_b0[8];
    int number;                                 // 0xb8
};
struct LoopTail {
    FlowBlock *block;                           // 0x0
    LoopTail *next;                             // 0x4
};

// Is there a tail of the loop whose block, or an arc leaving it to a block outside the loop, goes backwards?
// @ 0x1016bc30 forced 0,7,8,1,2,6,3,4,5,9,11,12,10; reg _number$1 edi
int __fastcall LoopTailsBadFlow(tagLOOP *loop)
{
    for (LoopTail *t = (LoopTail *)loop->blocks; t; t = t->next) {
        FlowBlock *b = t->block;
        int number = b->number;
        if (number < 0)
            return 1;
        for (FlowLink *l = b->arcs; l; l = l->next) {
            FlowBlock *to = l->block;
            if (to->loop != loop && to->number < number)
                return 1;
        }
    }
    return 0;
}

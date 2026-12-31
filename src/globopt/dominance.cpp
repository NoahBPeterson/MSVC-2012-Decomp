// Quick dominance checks over the flow graph's forced edges.
#include "tuple.h"
struct tagBLOCK;

struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *source;
    tagBLOCK *destination;
};

struct tagBLOCK {
    char field_0[0xc];
    tagARC *outgoing;                               // 0x0c
    char field_10[0xa8];
    int number;                                     // 0xb8
};


enum { KIND_BLOCK_MARKER = 0x19 };

// @ 0x1015d830 exact
unsigned char GoptQuickInstrPostDominates(Tuple *a, Tuple *b)
{
    tagBLOCK *ba = a->blk;
    tagBLOCK *bb = b->blk;
    if (ba != bb) {
        tagBLOCK *blk = bb;
        int num = ba->number;
        do {
            if (blk->number > num)
                break;
            tagARC *arc = blk->outgoing;
            if (!arc || arc->nextOut)
                break;
            blk = arc->destination;
        } while (ba != blk);
        return ba == blk;
    }
    for (Tuple *cur = b; cur; cur = cur->next) {
        if (cur->kind == KIND_BLOCK_MARKER)
            return 0;
        if (cur == a)
            return 1;
    }
    return 0;
}

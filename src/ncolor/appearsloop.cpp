// Does any tup of a block fall inside a loop?
#include "context.h"
#include "block.h"
struct LoopBv {
    char field_0[0xb8];
    unsigned first;                                 // 0xb8
};

struct LoopInfo {
    char field_0[0x14];
    LoopBv *start;                                  // 0x14
    LoopBv *end;                                    // 0x18
};

// @ 0x1018a140 exact
int NColAppearsInLoop(tagBLOCK *block)
{
    LoopInfo *info = (LoopInfo *)block->loops;
    unsigned i = info->start->first;
    unsigned last = info->end->first;
    do {
        if (((unsigned *&)tlsContext.appearances)[i])
            return 1;
        i++;
    } while (i <= last);
    return 0;
}

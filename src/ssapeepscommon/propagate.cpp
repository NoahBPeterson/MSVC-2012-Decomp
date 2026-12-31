#include "block.h"
class Tuple { public: char pad[0x38]; };


Tuple *__fastcall PpSsaDefInRange(Tuple *a, Tuple *b, Tuple *c);
int __fastcall PpCanPropagateForwardStep(Tuple *t, tagBLOCK *block);

// @ 0x10191de0 forced 0,2,6,3,4,8,10,11,5,9,1,7
int __fastcall PpCanPropagateForwardStep(Tuple *t, tagBLOCK *block)
{
    if (PpSsaDefInRange(block->first, block->last, t))
        return 0;
    unsigned flag = 0x100000;
    block->flags |= flag;
    for (tagBLOCK *p = block->inner; p; p = p->prev) {
        tagBLOCK *child = p->inner;
        if (child->flags & flag)
            continue;
        if (PpCanPropagateForwardStep(t, child))
            continue;
        return 0;
    }
    return 1;
}

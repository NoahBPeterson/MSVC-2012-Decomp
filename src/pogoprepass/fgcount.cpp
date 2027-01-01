#include "block.h"

// Recording a block's flow-graph count once. The count is a signed 64-bit value;
// keep its two halves in a union so the compiler copies them as two dwords.
union FGCount {
    __int64 value;
    struct { long low, high; } half;
};

// @ 0x1021a0c0 exact
void __fastcall PogoPrepSetFGCount(tagBLOCK *block, __int64 count)
{
    if (block->hasCount)
        return;
    FGCount c;
    c.value = count;
    block->low_d0 = c.half.low;
    block->hasCount = 1;
    block->high = c.half.high;
}

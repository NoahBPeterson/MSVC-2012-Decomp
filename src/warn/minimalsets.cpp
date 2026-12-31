#include "block.h"
struct tagBV;
void SbvAnd(tagBV *to, tagBV *with);

// Narrows the two sets of every block from `block` on.
// @ 0x1019ad20 exact
void ComputeMinimalSets(tagBLOCK *block)
{
    for (; block; block = block->next) {
        SbvAnd(block->field_48, block->field_38);
        SbvAnd(block->field_4c, block->field_3c);
    }
}

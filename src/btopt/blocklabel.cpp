#include "block.h"
#include "tuple.h"
tagSYMBOL *newlabel();
Tuple *FgMakeLabelInBlock(tagSYMBOL *label, tagBLOCK *block);

// The label at the start of a block, made when there is none.
// @ 0x10044760 forced 0,2,1
Tuple *BtGetBlkLabel(tagBLOCK *block)
{
    Tuple *t = block->first->next;
    if (t->kind == KIND_LABEL)
        return t;
    return FgMakeLabelInBlock(newlabel(), block);
}

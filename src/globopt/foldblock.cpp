// Folding the constant expressions of one basic block.
#include "globopt.h"
#include "context.h"

Tuple *__fastcall GoptConstantFold(Tuple *t, tagBLOCK *blk, tagFUNC *fn);

// @ 0x1015b970 forced 0,1,2,6,7,8,3,4,5; frame align pad
void __fastcall GoptSimpleConstantFoldBlock(tagBLOCK *blk, tagFUNC *fn)
{
    Tuple *t = ((Tuple *)blk->field_1c)->next;
    Tuple *end = blk->first;
    while (t != end) {
        tlsContext.nextTuple = t->next;
        unsigned char kind = t->kind;
        if (kind == 0xc || kind == 0x12 ||
            (t->opcode == 0x550 && ((Tuple *)t->src)->kind == 7))
            GoptConstantFold(t, blk, fn);
        t = tlsContext.nextTuple;
    }
}

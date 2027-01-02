#include "decls.h"

// @ 0x101b2e80 forced frame align pad
tagBLOCK *__fastcall LurNewBlock(tagFUNC *fn, tagBLOCK *b, tagBLOCK *c)
{
    tagBLOCK *saved = b;
    Tuple *blk = Tuple::MakeBlock();
    Tuple::InsertAfter(c->first->prev, blk);
    tagBLOCK *result = FgInsertBlock(fn, c, blk, c->first);
    result->loopDepth = saved->loopDepth;
    result->field_c0 = saved->field_c0;
    result->loop_int = saved->loop_int;
    return result;
}

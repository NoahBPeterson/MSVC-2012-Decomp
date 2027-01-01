// Loop and liveness helpers of the global-register pass.
#include "symbol.h"
#include "loop.h"

struct tagBV;



void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);

// @ 0x101c3a20 exact
void GrgUpdateLoopRefs(tagLOOP *loop, tagSYM *sym)
{
    if (!sym->field_38_bv || sym->kind == 0xd)
        return;
    tagSYM *inner = sym->parent_3c;
    if (inner)
        sym = inner;
    do {
        SbvSetBit(loop->field_38, *(unsigned int *)sym->field_38_bv);
        loop = loop->parent;
    } while (loop);
}

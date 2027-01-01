// Reference propagation through the loop tree of the global-register pass.
#include "loop.h"

struct tagBV;

void __fastcall SbvOr(tagBV *dst, tagBV *src);

// @ 0x1016b700 forced 0,4,5,1,3,2; frame align on
void PropagateRefsUp(tagLOOP *loop)
{
    if (!loop)
        return;
    do {
        PropagateRefsUp(loop->child);
        if (loop->parent)
            SbvOr(loop->parent->field_38, loop->field_38);
        loop = loop->next;
    } while (loop);
}

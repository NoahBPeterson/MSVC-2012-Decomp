#include "block.h"
#include "ssa.h"


typedef Tuple *(__fastcall *PropagateCB)(Tuple *, Tuple *, Tuple *);

// Test whether a peephole can be propagated backwards through a block tree.
// @ 0x1021f0d0 exact
int __fastcall PpCanPropagateBackwardStep(Tuple *t, tagBLOCK *b, PropagateCB cb)
{
    if (cb(b->first, b->last, t))
        return 0;
    b->flags |= 0x100000;
    for (tagBLOCK *p = b->child; p; p = p->next) {
        tagBLOCK *q = p->child;
        if (q->flags & 0x100000)
            continue;
        if (!PpCanPropagateBackwardStep(t, q, cb))
            return 0;
    }
    return 1;
}

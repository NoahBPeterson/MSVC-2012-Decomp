// Reduction-use checks in the loop unroller, lur.obj.
#include "lur.h"

int __fastcall LurSymsEqual(tagSYM *a, tagSYM *b);

// @ 0x101a2fa0 forced 0,1,10,11,2,3,4,9,5,8,6,7,14,12,13,15,16
int __fastcall LurReductionOnlyInStride(tagLOOP *loop, Tuple *t, tagSYM *sym)
{
    tagBLOCK *end = *(tagBLOCK **)loop->latch;
    for (tagBLOCK *block = loop->header; block != end; block = *(tagBLOCK **)block) {
        for (Tuple *p = block->first->next; p != block->last; p = p->next) {
            if (!(p->flags & 1) || p->opcode == 0x529)
                continue;
            for (Tuple *s = p->src; s; s = s->next)
                if (s->kind == 2 && LurSymsEqual(s->sym, sym) && p != t)
                    return 0;
        }
    }
    return 1;
}

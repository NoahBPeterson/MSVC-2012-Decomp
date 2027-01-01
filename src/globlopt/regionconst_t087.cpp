// Walk a region's instruction list for the value that defines a region constant.
#include "loop.h"
#include "globopt.h"


struct ConstRegion {
    char pad_0[0x1c];
    Tuple *first;                               // +0x1c
    Tuple *last;                                // +0x20
};

// @ 0x101596a0 forced 0,2,3,4,7,5,6,8,9,1; counts entry=1000 bi@9.0=0:0:0 fill; speed off; shrinkwrap off
Tuple *LoptGetRegionConstantValue(Tuple *t, tagLOOP *loop)
{
    if ((1u << t->kind) & 0x180)
        return t;
    ConstRegion *region = (ConstRegion *)loop->field_10_void;
    for (Tuple *p = region->first->next; p != region->last; p = p->next) {
        if (p->opcode == 0x510 && !Tuple::CmpLeafs(p->dst, t)) {
            Tuple *src = p->src;
            if ((1u << src->kind) & 0x180)
                t = src;
            break;
        }
    }
    return t;
}

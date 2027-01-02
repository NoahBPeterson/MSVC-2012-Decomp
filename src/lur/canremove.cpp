#include "decls.h"

// @ 0x10172da0 forced 0,5,6,7,1,2,3,4,9,11,8,10; frame align pad
int __fastcall LurCanRemoveEntireLoop(tagLOOP *loop)
{
    Tuple *t = loop->header->first->next;
    Tuple *first = t;
    Tuple *p = (Tuple *)loop->latch->last;
    Tuple *last = p->prev;
    Tuple *beforeLast = last->prev;
    for (; t; t = t->next) {
        if (t == last)
            return 1;
        if (t == first || t == beforeLast)
            continue;
        if (LurLinearStrideOverhead(t, loop))
            continue;
        return 0;
    }
    return 1;
}

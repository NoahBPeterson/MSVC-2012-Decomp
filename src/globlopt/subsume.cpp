// Finding the tuple in a loop's chain whose leaves subsume another tuple's.
#include "loop.h"
#include "tuple.h"


// @ 0x101ac100 forced 0,3,4,1,2,5,7,6
Tuple *__fastcall LoptGetSubsumeInfo(Tuple *a, tagLOOP *loop)
{
    Tuple *t = loop->chain;
    while (t) {
        Tuple *next = t->next;
        if (!Tuple::CmpLeafs(a, next->src))
            return next;
        t = t->leaf;
    }
    return 0;
}

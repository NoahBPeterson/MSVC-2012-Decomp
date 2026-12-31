// Finding a loop's initial value by comparing a tuple against the destinations of a chain.
#include "tuple.h"

struct tagLOOP {
    char pad_0[0x3c];
    Tuple *chain;                                  // 0x3c
};

// @ 0x10158e70 forced 0,3,4,1,2,6,7,5
Tuple *__fastcall LoptGetInitInfo(Tuple *a, tagLOOP *loop)
{
    Tuple *t = loop->chain;
    while (t) {
        Tuple *next = t->next;
        if (!Tuple::CmpLeafs(a, next->dst))
            return next->src;
        t = t->leaf;
    }
    return 0;
}

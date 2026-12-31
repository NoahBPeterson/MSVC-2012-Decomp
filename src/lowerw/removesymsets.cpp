// Removing symbol-set tuples from a lowered instruction's operand lists.
#include "tuple.h"

// @ 0x101a5410 forced 0,1,3,4,5,7,8,2,6
void __fastcall WvmLoRemoveSymSets(Tuple *t)
{
    Tuple *p = t->src;
    while (p) {
        Tuple *next = p->next;
        if (p->kind == 0x0b)
            Tuple::UnlinkSrc(t, p);
        p = next;
    }
    for (Tuple *q = t->dst; q; ) {
        Tuple *next = q->next;
        if (q->kind == 0x0b)
            Tuple::UnlinkDst(t, q);
        q = next;
    }
}

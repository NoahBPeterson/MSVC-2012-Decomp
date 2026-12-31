#include "tuple.h"
int PpSsaIsMemLeaf(Tuple *leaf, long *offset);

// The first operand of a tuple that refers to memory, the destination first.
// @ 0x1007d8a0 forced 0,1,9,2,5,6,3,4,7,8
Tuple *PpSsaHasMemLeaf(Tuple *t, long *offset)
{
    Tuple *s = t->dst;
    if (PpSsaIsMemLeaf(s, 0))
        return s;
    for (s = t->src; s; s = s->next)
        if (PpSsaIsMemLeaf(s, 0))
            return s;
    return 0;
}

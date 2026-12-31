// Returns whether a call tuple's result is assigned in the immediately following tuple.
#include "tuple.h"

// @ 0x10181940 forced 0,5,6,1,2/3,4
int __fastcall PtInlTupCallAssignedInNextTuple(Tuple *call)
{
    Tuple *dst = call->dst;
    if (!dst)
        return 0;
    Tuple *next = call->next;
    if (!next || next->opcode != 0x510)
        return 0;
    Tuple *src = next->src;
    if (src->kind != 2)
        return 0;
    return dst->sym == src->sym;
}

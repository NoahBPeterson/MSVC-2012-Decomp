// Deciding whether an inline candidate is bad.
#include "callgraph.h"
#include "tuple.h"
#pragma pack(push, 1)
#pragma pack(pop)

struct tagFUNC;
extern int __fastcall InlInvariantArgs(Tuple *t);

// @ 0x10109450 forced 0,1,2,3,4,9,10,5,6,7,8
int __fastcall InlBadCandidate(tagCALLGRAPHNODE *node, Tuple *t, int a, tagFUNC *func)
{
    (void)func;
    if (!t->dst && ((node->flags_fc_u8 & 0x10) || node->callees) && !Tuple::QueryCallSideEffect(t) ||
        a && !(node->flags_fc_u8 & 0x20) && !Tuple::QueryCallSideEffect(t) && InlInvariantArgs(t))
        return 1;
    return 0;
}

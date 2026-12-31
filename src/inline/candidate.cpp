// Deciding whether an inline candidate is bad.
#include "tuple.h"
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char pad_0[0xc];
    void *field_c;
    char pad_10[0xfc - 0x10];
    unsigned char flags_fc;
};
#pragma pack(pop)

struct tagFUNC;
extern int __fastcall InlInvariantArgs(Tuple *t);

// @ 0x10109450 forced 0,1,2,3,4,9,10,5,6,7,8
int __fastcall InlBadCandidate(tagCALLGRAPHNODE *node, Tuple *t, int a, tagFUNC *func)
{
    (void)func;
    if (!t->dst && ((node->flags_fc & 0x10) || node->field_c) && !Tuple::QueryCallSideEffect(t) ||
        a && !(node->flags_fc & 0x20) && !Tuple::QueryCallSideEffect(t) && InlInvariantArgs(t))
        return 1;
    return 0;
}

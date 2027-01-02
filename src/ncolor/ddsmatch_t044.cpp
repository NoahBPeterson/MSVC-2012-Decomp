#include "tuple.h"

int MscIsTupCopy(Tuple *t, int n);
unsigned char MscAvoidGlobalRefetching(Tuple *src);

// A register loaded from memory by a plain copy.
static __forceinline int IsLoad(Tuple *t)
{
    return MscIsTupCopy(t, 0) && t->dst->kind == KIND_REG && (t->src->kind == 6 || t->src->kind == 2);
}

// A copy from memory can head off either DDS pattern if the source is costly to reload.
// @ 0x1017ad80 forced 0,1,2,3,6,7,8,9,13,14,4,5,10,11,12; conv ?MscIsTupCopy@@YIHPAVTuple@@H@Z dead=1
int NColDdsMatchPatternY(Tuple *t)
{
    if (IsLoad(t) && MscAvoidGlobalRefetching(t->src))
        return 0;
    return IsLoad(t) && t->src->kind == 2 && !t->dst->next;
}

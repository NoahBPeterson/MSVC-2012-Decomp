#include "tuple.h"

int MscIsTupCopy(Tuple *t, int n);
unsigned char MscAvoidGlobalRefetching(Tuple *src);

// A copy from memory can head off either DDS pattern if the source is costly to reload.
// @ 0x1017adf0 forced 0,1,2,3,5,6,7,14,15,4~,8,9,10,11,12,13; conv ?MscIsTupCopy@@YIHPAVTuple@@H@Z dead=1; frame align pad
int NColDdsMatchPatternX(Tuple *a, Tuple *b)
{
    if (MscIsTupCopy(a, 0) && a->dst->kind == KIND_REG &&
        (a->src->kind == 6 || a->src->kind == 2) && MscAvoidGlobalRefetching(a->src))
        return 0;
    if (!b || !MscIsTupCopy(b, 0) || b->src->kind != KIND_REG)
        return 0;
    // Check for a memory destination before narrowing the match to kind 2.
    unsigned char kind = b->dst->kind;
    if (kind != 2 && kind != 6)
        return 0;
    if (b->dst->kind != 2 || !b->dst->field_24)
        return 0;
    if (b->src->field_28 != a->dst->field_28)
        return 0;
    return b->src->field_24 == a->dst->field_24;
}

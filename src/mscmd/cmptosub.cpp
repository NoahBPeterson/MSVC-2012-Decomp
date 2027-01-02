// Says whether a compare can be replaced by the flags of a subtraction.
#include "symbol.h"
#include "tuple.h"
int MscCmpToSubLegalSrc(Tuple *t, unsigned char condition, Tuple *sub);
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
static __forceinline int IsKind(unsigned char kind, int wanted) { return kind == wanted; }
static __forceinline int GetSize(Tuple *t) { return *(unsigned short *)&t->type & 0xfff; }
// The original reads the next tuple through a volatile pointer: each read is a load.
static __forceinline Tuple *NextOf(Tuple *t) { Tuple *volatile &next = t->next; return next; }
// @ 0x101d56a0 exact
int MscCmpToSubIsLegal(Tuple *t, unsigned char condition, Tuple *sub)
{
    if (!sub || t->opcode != 0x53d)
        return 0;
    if (!In(t->type.bits >> 12 & 0x1f, 0x1e))
        return 0;
    if (GetSize(t) != 8 && GetSize(t) != 4)
        return 0;
    Tuple *src = t->src;
    if (src->kind == 7 && IsKind(NextOf(src)->kind, 7))
        return 0;
    if (src->kind == 7 && !src->value)
        return 0;
    if (IsKind(NextOf(src)->kind, 7)) {
        Tuple *second = NextOf(src);
        if (!second->value)
            return 0;
    }
    if (condition == 1 || condition == 2)
        return 1;
    return MscCmpToSubLegalSrc(t, condition, sub) != 0;
}

// Whether an expression tree reads only registers, so that it can be computed again anywhere.
struct tagBLOCK;
struct tagPROBEINFO;
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
#include "symbol.h"
#include "accessors.h"
CHECKED_READ(def)
// Whether the leaf is a temporary that has a single definition.
static __forceinline bool HasDef(Tuple *leaf) { return (1 << leaf->kind & 6) && Read_def(leaf->sym); }
static __forceinline bool HasTree(Tuple *leaf)
{
    return (leaf->src && HasDef(leaf->src)) || (leaf->dst && HasDef(leaf->dst));
}
// @ 0x101accd0 forced 0,1,2,5,9,26,10,11,18,21,22,19,20,24,25,6,7,8,4,3,23/12,13,14,15,16,17; reg t381 ebx
int OptIsPureTree(Tuple *t)
{
    if (In(t->kind, 0xffe)) {
        if ((1 << (signed char)t->kind & 6) && Read_def(t->sym))
            return OptIsPureTree(Read_def(t->sym));
        if ((1 << (signed char)t->kind & 0x60) && t->src && HasDef(t->src))
            return OptIsPureTree(Read_def(t->src->sym));
        return 1;
    }
    if (t->size != 2)
        return 0;
    if ((1 << t->dst->kind & 0x60) && HasTree(t->dst))
        return 0;
    for (Tuple *src = t->src; src; src = src->next)
        if (!OptIsPureTree(src))
            return 0;
    return 1;
}

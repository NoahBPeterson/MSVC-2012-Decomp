// Unlinks and frees an expression tree together with the single definitions its operands come from.
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagSYM {
    TupleType type;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char flags;            // 0xb
    int field_c[3];
    Tuple *def;                     // 0x18
    int field_1c[2];
    unsigned long field_24;
};
static __forceinline bool HasDef(Tuple *leaf)
{
    return (1 << leaf->kind & 6) && leaf->sym->def;
}
// @ 0x1008d2d0 forced 0,1,2,3,4,12,11,7,8,9,10,6,13,14,15,16,17,21,18,5/19,20; counts entry=1000 fill; speed off; conv ?Free@Tuple@@SIXPAV1@@Z dead=0; frame align on
void SduRemoveTree(Tuple *t)
{
    if (!(1 << t->kind & 0xffe)) {
        for (Tuple *src = t->src; src; src = src->next)
            if (HasDef(src))
                SduRemoveTree(src->sym->def);
    } else if (HasDef(t))
        SduRemoveTree(t->sym->def);
    else if (t->kind == 6 && (!t->src || HasDef(t->src)) && (!t->dst || HasDef(t->dst)))
        SduRemoveTree(t->src->sym->def);
    Tuple::Unlink(t);
    Tuple::Free(t);
}

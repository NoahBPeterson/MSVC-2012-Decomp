// Turns an operation and the copy that follows it into one operation on the destination.
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    union { tagSYMLINK *owner; tagSYM *first; };
    tagSYM *next;
    int field_14;
    Tuple *def;
    int field_1c;
    int number;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    Tuple *last;
};
// Whether the leaf is a register whose only definition is known.
static __forceinline bool IsSdu(Tuple *leaf)
{
    return leaf->kind == 1 && leaf->reg && leaf->sym->kind == 3 && leaf->sym->def;
}
// @ 0x101ac3d0 forced 0,1,2,3,5,7,4/6; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; frame align pad; reg _src$1 ecx
void opeq_xform(Tuple *t, Tuple *a, Tuple *b, Tuple *c)
{
    Tuple *src = t->src;
    if (!IsSdu(src))
        Tuple::MakeUnary(0x510, c->type, c->dst, t->dst, Tuple::InsertAfter, t);
    Tuple *made = Tuple::MakeBinary(c->opcode, t->type, t->dst, a, b, 0, 0);
    if (Tuple::HasVolatile(made))
        Tuple::Volatilize(made, 0);
    Tuple::CopyDebugTags(made, t);
    Tuple::Replace(t, made);
    Tuple::Remove(c, 0);
}

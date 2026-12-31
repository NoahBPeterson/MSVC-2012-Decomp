// build: ltcg /Ob1
// Moves the expression tree a tuple reads in front of it and scales its use counts.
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
__declspec(noinline) void Tuple::Unlink(Tuple *t)
{
    if (t->prev)
        t->prev->next = t->next;
    if (t->next)
        t->next->prev = t->prev;
    t->prev = 0;
    t->next = 0;
}
Tuple *MoveExprTuple(Tuple *, Tuple *, int);
// @ 0x100b8d10 forced 0,2,3,4,5,6,8,9,10,12,7,1,11; reg _src$1 edi
Tuple *MoveExpr(Tuple *t, int depth)
{
    Tuple *first = t;
    for (Tuple *src = t->opcode == 0x552 ? t->src->next : t->src; src; src = src->next) {
        if (1 << src->kind & 6) {
            Tuple *def = src->sym->def;
            if (def) {
                Tuple::Unlink(def);
                def->depth += depth;
                Tuple::InsertBefore(first, def);
                first = MoveExpr(def, depth);
            }
        }
    }
    if (t->opcode == 0x552)
        first = MoveExprTuple(t->src, first, depth);
    return first;
}

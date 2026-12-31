// Pops a value off the MSIL stack, dropping the definition that produced it when it has no other effect.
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
Tuple *SduRemoveNoEffectDef(Tuple *);
// @ 0x101ff9a0 forced frame align pad
Tuple *MSILPop(Tuple *t, Tuple *where)
{
    if (t->kind == 2 && (t->sym->field_38 & 2)) {
        Tuple *instr = Tuple::FindPrevInstr(where);
        Tuple::RemoveDst(instr, instr->dst);
    } else if ((1 << t->kind & 6) && t->sym->def)
        SduRemoveNoEffectDef(t);
    else if (t->kind == 6) {
        Tuple *src = t->src;
        if ((1 << src->kind & 6) && src->sym->def)
            SduRemoveNoEffectDef(src);
    }
    Tuple *result = t->prev;
    Tuple::Free(t);
    return result;
}

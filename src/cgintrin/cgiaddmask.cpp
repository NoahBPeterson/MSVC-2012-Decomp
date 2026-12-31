// Gives an intrinsic a mask operand: a new user variable of the intrinsic's type, appended as a source and returned.
#include "tuple.h"
struct tagSYM;
struct tagSYMBOL;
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
tagSYM *SymMakeUserVar(tagSYMBOL *);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
// @ 0x10248dc0 forced frame align pad; reg s17 eax
void CgiAddMask(Tuple *t, tagSYMBOL *sym, Tuple **args)
{
    tagSYM *var = SymMakeUserVar(sym);
    var->field_b |= 0x10;
    TupleType type = t->type;
    Tuple *mask = Tuple::MakeSym(0x4fd, type, SymMakeEquiv(var, type, type.bits & 0xfff, 0));
    Tuple::AppendSrc(t, mask);
    args[1] = mask;
}

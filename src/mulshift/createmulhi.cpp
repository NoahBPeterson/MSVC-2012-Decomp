#include "tuple.h"
struct tagSYM {
    char field_0[0x18];
    Tuple *def;
};

// Makes the instruction for the high half of a product, with a new register for it if none is given.
// @ 0x10158330 exact
Tuple *MsCreateMulHi(TupleType type, Tuple *dst, Tuple *a, Tuple *b, Tuple *where)
{
    int isNew = 0;
    if (!dst) {
        isNew = 1;
        dst = Tuple::MakeTmpReg(type);
    }
    Tuple *t = Tuple::MakeBinary(0x52f, type, dst, a, b, Tuple::InsertBefore, where);
    if (isNew)
        dst->sym->def = t;
    return t;
}

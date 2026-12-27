// Branch instruction lowering in lowerw.obj.
#include "context.h"
class Tuple;
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    char field_0[0x44];
    unsigned short field_44;
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *,
                             Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
};

// @ 0x100eb0d0 forced frame align pad
Tuple *__fastcall WvmMakeBranch(unsigned long opcode, TupleType ty, unsigned char flag, Tuple *t)
{
    Tuple *r = Tuple::MakeBranch(opcode, flag, t, 0, 0, Tuple::InsertBefore, tlsContext.insertPlace);
    r->field_44 = (unsigned short)ty.bits;
    return r;
}

// Branch instruction lowering in lowerw.obj.
#include "context.h"
class Tuple;
#include "tuple.h"

// @ 0x100eb0d0 forced frame align pad
Tuple *__fastcall WvmMakeBranch(unsigned long opcode, TupleType ty, unsigned char flag, Tuple *t)
{
    Tuple *r = Tuple::MakeBranch(opcode, flag, t, 0, 0, Tuple::InsertBefore, tlsContext.insertPlace);
    *(unsigned short *)&r->field_44 = (unsigned short)ty.bits;
    return r;
}

// cgintrin.obj: a shift intrinsic.
#include "tuple.h"


extern TupleType g_103fa5cc;          // the type the count of the shift is forced to


Tuple *__fastcall LoForceOprToType(Tuple *t, TupleType ty, Tuple *dst);

// The shift itself, with its count forced to the type of a shift count, put in front of the instruction.
// @ 0x10155ad0 exact
Tuple *__fastcall CgiShift(Tuple *t, Tuple **args, const unsigned long opcode)
{
    return Tuple::MakeBinary(opcode, t->type, t->dst, args[0], LoForceOprToType(args[1], g_103fa5cc, t),
                             Tuple::InsertBefore, t);
}

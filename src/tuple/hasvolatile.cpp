// tuple.obj: whether a tuple touches volatile storage.
#include "tuple.h"

// An operand (the kinds 1 to 6) is volatile by a flag of its own; an instruction is when a source of it is
// or a destination of it is.
// @ 0x100641c0 open 88% other: the original writes its ones with mov (as a build for speed does) and shares one
// return of 1 among the three tests; under /O1 this build uses xor and inc, and under /O2 it is seven bytes longer
int Tuple::HasVolatile(Tuple *t)
{
    if (((1 << t->kind) & 0x7e) != 0) {
        if (t->operandFlags & 0x100)
            return 1;
    } else if (t->flags & TUPLE_IS_INSTR) {
        if (HasVolatileSrc(t))
            return 1;
        if (HasVolatileDst(t))
            return 1;
    }
    return 0;
}

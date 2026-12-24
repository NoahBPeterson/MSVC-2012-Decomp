// The value a no-op operator folds to, and the constant it builds.
#include "tuple.h"

struct s_realt { float value; };
extern s_realt Flzero, Flone;

// The tests stand in the order the original's code makes them; the author probably wrote a switch, and the test for 0x530,
// which is never reached with that value, is left over from it.
// @ 0x1004cf50 forced 0,8,9,10,1,2,3,5,4/6,7
__int64 __fastcall nop_val(Tuple *t)
{
    // 0 and -1 have equal halves: the original sets the low one and shares the copy to the high one.
    union {
        __int64 whole;
        struct { int low, high; } half;
    } value;
    unsigned op = t->opcode;
    do {
        if (op <= 0x52d) value.half.low = 0;
        else if (op == 0x52e) { value.whole = 1; break; }
        else if (op == 0x531) value.half.low = -1;
        else if (op <= 0x533) value.half.low = 0;
        else if (op == 0x530) value.half.low = 0;
        else if (op == 0x534) { value.whole = 1; break; }
        else value.half.low = 0;
        value.half.high = value.half.low;
    } while (0);
    return value.whole;
}

// @ 0x1004cef0 forced 0,1,5,2,3,4
Tuple *__fastcall nop_const(Tuple *t)
{
    TupleType ty;
    ty = t->type;
    unsigned mask = (1 << ty.BaseType()) & 0x1e;
    if (mask)
        return Tuple::MakeIntConst(ty, nop_val(t));
    __int64 v = nop_val(t);
    return Tuple::MakeFloatConst(ty, v == 0 ? &Flzero : &Flone);
}

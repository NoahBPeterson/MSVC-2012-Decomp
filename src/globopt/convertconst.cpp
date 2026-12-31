// build: /GS
// Converting a tuple's integer constant to the type of an instruction.
#include "tuple.h"
#include "real_constant.h"


// Declared here, not in tuple.h: one more declaration there changes the code c2 makes for NColSubsumption (0x1009ab40).

extern TupleType g_103e7930;
extern TupleType g_103e7920;

// An integer constant keeps its value where a register operand has its symbols.
static __forceinline __int64 &IntValue(Tuple *t) { return *(__int64 *)&t->field_28; }

// The original keeps the integer in the upper half of an eight-byte local whose lower half nothing uses (its frame has
// four unused bytes just below the integer). What the lower half was is not known.
struct IntOperand {
    int field_0;
    int value;
};

// @ 0x10192ca0 forced 0,1,2,9,3/4,5,6,7,8
Tuple *__fastcall GoptConvertConstant(TupleType type, Tuple *t)
{
    if ((1 << type.BaseType()) & 0x1e) {
        __int64 old = IntValue(t);
        IntValue(t) = Tuple::FixIval(IntValue(t), type);
        if (old != IntValue(t))
            t->operandFlags |= 0x10000;
    } else {
        s_realt real;
        IntOperand low;
        low.value = t->field_28;
        if ((t->type.bits & 0x1f000) == 0x1000) {
            GoptConvertConstant(g_103e7930, t);
            real.value = low.value;
        } else {
            GoptConvertConstant(g_103e7920, t);
            real.value = (unsigned)low.value;
        }
        real.precision = 4;
        t = Tuple::MakeFloatConst(type, &real);
    }
    t->type = type;
    return t;
}

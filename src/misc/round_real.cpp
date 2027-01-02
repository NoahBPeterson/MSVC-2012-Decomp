// build: ltcg /Ob1
#include "real_tuple.h"

// The size of a tuple's type: the old Tuple had this as a member function, the shared header has it on TupleType.
static inline unsigned short TupleSize(const Tuple *t)
{
    return t->type.bits & 0xfff;
}

// @ 0x100f5150 forced 0,2,3,4,1; frame align pad
void MscRoundFloatToSize(Tuple *tuple)
{
    if (TupleSize(tuple) == 4) {
        s_realt *real = (s_realt *)tuple->Real();
        float value;
        _FMrt_r4(real, &value);
        real->value = value;
        real->precision = 4;
    } else if (TupleSize(tuple) == 8) {
        ((s_realt *)tuple->Real())->precision = 8;
    }
}

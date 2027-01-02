// build: ltcg /Ob1
#include "real_tuple.h"

// The size of a tuple's type: the old Tuple had this as a member function, the shared header has it on TupleType.
static inline unsigned short TupleSize(const Tuple *t)
{
    return t->type.bits & 0xfff;
}

// Only the fraction bits participate in the test.
// @ 0x101ab3e0 forced 0,1,2,3,5,6,4
unsigned char FPMIsPowTwo(Tuple *tuple)
{
    union {
        float single;
        double wide;
        unsigned __int64 bits;
    } value;
    if (TupleSize(tuple) != 4) {
        value.wide = tuple->Real()->value;
        if (value.bits & 0xfffffffffffffULL)
            return 0;
    } else {
        _FMrt_r4(tuple->Real(), &value.single);
        if (value.bits & 0x7fffffULL)
            return 0;
    }
    return 1;
}

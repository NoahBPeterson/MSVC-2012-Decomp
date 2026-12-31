// tuple.obj: comparing a tuple's integer value with one adjusted to the tuple's type.
#include "tuple.h"



// 0 when the tuple's value is the value adjusted to the tuple's type, 1 when it is more, -1 when it is less.
// @ 0x101a4970 forced 0,1,2,9,4,5,6,8,7,3
int Tuple::CmpIval(Tuple *t, __int64 value)
{
    __int64 fixed = FixIval(value, t->type);
    if (t->ival == fixed)
        return 0;
    if (t->ival < fixed)
        return -1;
    return 1;
}

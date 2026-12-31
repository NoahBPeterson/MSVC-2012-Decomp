#include "tuple.h"

// The smallest value of a signed integer type, as a bit pattern of its size.
// @ 0x10043320 exact
__int64 TupleType::MinInt() const
{
    if ((bits & 0x1f000) == 0x1000)
        return (__int64)1 << (((unsigned short)bits & 0xfff) * 8 - 1);
    return 0;
}

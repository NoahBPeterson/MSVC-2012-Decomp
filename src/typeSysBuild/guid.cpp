// guiddef.h's operator==, which the compiler kept as a function.
#include "guid.h"

extern "C" int IsEqualGUID(const _GUID &a, const _GUID &b);

// @ 0x101b3f90 exact
extern "C" bool operator==(const _GUID &a, const _GUID &b)
{
    return !!IsEqualGUID(a, b);
}

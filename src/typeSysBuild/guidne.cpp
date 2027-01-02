// guiddef.h's operator!=. In a file of its own: next to the body of operator== the compiler knows what that returns.
#include "guid.h"

extern "C" bool operator==(const _GUID &a, const _GUID &b);

// @ 0x101b3f80 exact
extern "C" bool operator!=(const _GUID &a, const _GUID &b)
{
    return !(a == b);
}

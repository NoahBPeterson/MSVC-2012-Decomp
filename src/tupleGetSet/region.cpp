// Where a tuple belongs.
#include "tuple.h"

extern __declspec(thread) int tls_123f4;       // while it is set, a tuple goes into no region; what sets it is not known

// Put the tuple into region, or into none while tls_123f4 is set. (A tuple's +0x1c is its `block` in tuple.h;
// here it holds the region.)
// @ 0x1004d720 exact
void Tuple::set_region(tagREGION *region)
{
    block = (tagBLOCK *)(tls_123f4 ? 0 : region);
}

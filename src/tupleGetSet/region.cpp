// Where a tuple belongs.
#include "tuple.h"
#include "context.h"

// Put the tuple into region, or into none while tlsContext.managed is set. (A tuple's +0x1c is its `block` in tuple.h;
// here it holds the region.)
// @ 0x1004d720 exact
void Tuple::set_region(tagREGION *region)
{
    block = (tagBLOCK *)(tlsContext.managed ? 0 : region);
}

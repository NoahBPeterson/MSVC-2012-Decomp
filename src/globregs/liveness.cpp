#include "block.h"
#include "internal.h"
#include "context.h"


// Double the bits without signed overflow, then compare signed high halves.
// @ 0x101c3a60 exact
int ShouldExtendLiveness(tagBLOCK *a, tagBLOCK *b)
{
    if (tlsContext.favorSpeed && (__int64)((unsigned __int64)a->count * 2) < b->count)
        return 0;
    return 1;
}

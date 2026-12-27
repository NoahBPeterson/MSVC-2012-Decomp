#include "internal.h"
#include "context.h"

struct tagBLOCK {
    char pad_0[0xd0];
    __int64 field_d0;
};

// Double the bits without signed overflow, then compare signed high halves.
// @ 0x101c3a60 exact
int ShouldExtendLiveness(tagBLOCK *a, tagBLOCK *b)
{
    if (tlsContext.favorSpeed && (__int64)((unsigned __int64)a->field_d0 * 2) < b->field_d0)
        return 0;
    return 1;
}

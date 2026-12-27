// The emitter's state (callStubInfo): one per thread, made when first asked for; and small readers of it.
#include "context.h"
struct callStubInfo {
    char field_0[0x88];
    unsigned *blockCounts;                          // 0x88: extra entries per block
    void *field_8c;
};
template<int Pool, class T> T *Allocate();

// @ 0x102342d0 exact
callStubInfo *sub_102342d0()
{
    if (!tlsContext.tls_1158c)
        tlsContext.tls_1158c = Allocate<0, callStubInfo>();
    return tlsContext.tls_1158c;
}

// @ 0x10233c40 exact
unsigned sub_10233c40(unsigned block)
{
    callStubInfo *info = sub_102342d0();
    unsigned count = 0;
    if (info->blockCounts)
        count = sub_102342d0()->blockCounts[block];
    return count;
}

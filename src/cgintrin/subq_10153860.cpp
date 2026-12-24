// @ 0x10153860 forced 0,1,2,7,8,11,13,14,15,16,17,18,19,21,3,20/4,5,6,9,10,12
// Is an aligned memcpy block move worth unrolling with 16-byte XMM moves?
#include "memory_args.h"

struct tagMOD {
    char field_0[0x363];
    unsigned char field_363;                       // 0x363
};

// The thread's state from its byte 8 on.
struct ThreadState {
    char field_0[0x848];
    tagMOD *module;                                // 0x848
};

extern __declspec(thread) ThreadState tls_8;
extern __declspec(thread) tagMOD *tls_850;
extern __declspec(thread) int tls_dd08;            // optimising for speed

int CgiGcpuBlockIntrinBreakAlignOracle(Tuple *, Tuple *[]);
int CgiFloatCopyCandidate(int, unsigned __int64, Tuple *[]);

static __forceinline int UnrollLimit()
{
    int limit = tls_dd08 ? 10 : 4;
    __assume(limit > 0);
    return limit;
}

static __forceinline unsigned char HasXmm()
{
    ThreadState *state = &tls_8;
    __assume(state != 0);
    unsigned char has = state->module->field_363;
    __assume(state != 0);
    return has;
}

static __forceinline unsigned short IntrinsicOf(Tuple *t)
{
    unsigned short value = t->intrinsic;
    __assume(t != 0);
    return value;
}

static __forceinline unsigned char Field4a(Tuple *t)
{
    unsigned char value = ((unsigned char *)t)[0x4a];
    __assume(t != 0);
    return value;
}

int CgiGcpuMemcpyBlkMovAlignedXMMUnrollWorthIt(Tuple *t, Tuple **const args, int count, unsigned __int64 bytes,
                                               int dstAlignment, int srcAlignment)
{
    int alignment = dstAlignment > srcAlignment ? dstAlignment : srcAlignment;
    if (alignment < 16) {
        if (!HasXmm() || Field4a(t) || CgiFloatCopyCandidate(alignment, bytes, args))
            return 0;
    }
    if (count < 1 || count > 4)
        return 0;
    if (IntrinsicOf(t) == 0x96 && dstAlignment != srcAlignment && !CgiGcpuBlockIntrinBreakAlignOracle(t, args))
        return 0;
    unsigned __int64 transfers;
    if (tls_850->field_363)
        transfers = bytes / 16;
    else
        transfers = bytes / alignment;
    int limit = UnrollLimit();
    if (transfers > 0 && transfers < limit)
        return 1;
    return 0;
}

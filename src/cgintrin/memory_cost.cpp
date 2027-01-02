// build: /Ob1
#include "memory_args.h"
#include "context.h"

int CgiGcpuBlockIntrinBreakAlignOracle(Tuple *, Tuple *[]);

static __forceinline int UnrollLimit()
{
    return tlsContext.favorSpeed ? 10 : 4;
}

// @ 0x101553a0 forced 0,1,2,4,5,6,7,9,8,3
int CgiGcpuBlkInitOrMovUnrollWorthIt(Tuple *t, Tuple *args[], int count)
{
    if (count != 1)
        return 0;
    __int64 transfers;
    if (CgiGcpuBlockIntrinBreakAlignOracle(t, args))
        transfers = (short)t->elementSize * args[2]->value / 8;
    else
        transfers = args[2]->value;
    if (transfers <= UnrollLimit())
        return 1;
    return 0;
}

static __forceinline int UnrollMemoryOp(Tuple *t, Tuple *args[], int count,
                                        unsigned __int64 bytes, int alignment)
{
    if (!alignment || count != 1)
        return 0;
    unsigned __int64 transfers;
    if (CgiGcpuBlockIntrinBreakAlignOracle(t, args))
        transfers = bytes / 8;
    else
        transfers = bytes / alignment;
    int result = 0;
    if (transfers < UnrollLimit())
        result = 1;
    return result;
}

// @ 0x101ae970 forced 0,1,11,12,2,3,5,6,7,8,10,9,4
int CgiGcpuMemsetUnrollWorthIt(Tuple *t, Tuple *args[], int count, unsigned __int64 bytes, int alignment)
{
    return UnrollMemoryOp(t, args, count, bytes, alignment);
}

// @ 0x101af150 forced 0,1,11,12,2,3,5,6,7,8,10,9/4
int CgiGcpuMemcpyUnrollWorthIt(Tuple *t, Tuple *args[], int count, unsigned __int64 bytes, int alignment)
{
    return UnrollMemoryOp(t, args, count, bytes, alignment);
}

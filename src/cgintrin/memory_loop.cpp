// build: ltcg /Ob1
#include "memory_args.h"
#include "accessors.h"
#include "context.h"

CHECKED_READ(intrinsic)
CHECKED_READ(kind)
CHECKED_READ(value)
CHECKED_READ(elementSize)

int CgiBlkMovToCallLegal(Tuple *, Tuple *[]);

// @ 0x101af070 forced 0,1,8,2,7/3,4,5,6
int CgiGcpuBlkInitOrMovToCallWorthIt(Tuple *t, Tuple *args[], int, int allowCall)
{
    if (!allowCall)
        return 0;
    if (Read_intrinsic(t) == 0x97) {
        Tuple *fill = args[1];
        if (Read_kind(fill) == 7 && !Read_value(fill))
            return 1;
        return Read_elementSize(t) == 1;
    }
    return CgiBlkMovToCallLegal(t, args) != 0;
}

// @ 0x101af000 forced 0,1,7,8,2,4,6,5,3~
int CgiGcpuBlkInitOrMovToLoopWorthIt(Tuple *t, Tuple *args[], int count,
                                    unsigned __int64, int alignment, int allowCall)
{
    if (!tlsContext.favorSpeed || (unsigned)count - 2 > 1)
        return 0;
    if (args[1]->kind == 7 || args[1]->type.Size() == 8) {
        if (alignment == 8)
            return 1;
        return !CgiGcpuBlkInitOrMovToCallWorthIt(t, args, alignment, allowCall);
    }
    return 0;
}

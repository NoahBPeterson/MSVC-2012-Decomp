#include "tuple.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

extern __declspec(thread) int tls_dd08;
int CgiAllUsesCompareWithZero(Tuple *, int, int *);

// @ 0x101aecb0 exact
int CgiGcpuMemcpyAlignedStringWorthIt(Tuple *, Tuple *[], int, unsigned __int64, int align)
{
    // Both call sites in CgiBestBlockIntrinExpansionMethod pass only the 5th argument (sub esp, 0xc);
    // the original tested align in a compound guard before returning 0, keeping the /Oy- EBP frame.
    if (!align || align < 4)
        return 0;
    return 0;
}

// The same answer for memset. The linker keeps one copy of the two.
int CgiGcpuMemsetAlignedStringWorthIt(Tuple *, Tuple *[], int, unsigned __int64, int align)
{
    if (!align || align < 4)
        return 0;
    return 0;
}

// @ 0x101af0e0 forced 0,1,3,2
int CgiGcpuMemcpyToLoopWorthIt(Tuple *, Tuple *[], int count, unsigned __int64, int, int)
{
    if (tls_dd08)
        return (unsigned)count - 2 <= 2;
    return 0;
}

// Count full eight-byte transfers and one transfer per remaining power of two.
// The __assume after each remainder keeps the additions in this order.
// @ 0x1014e870 exact
unsigned __int64 CgiEstimateUnrolledCount(unsigned __int64 bytes, unsigned __int64)
{
    unsigned __int64 count = bytes / 8;
    bytes %= 8;
    __assume(bytes < 8);
    count += bytes / 4;
    bytes %= 4;
    __assume(bytes < 8);
    count += bytes / 2;
    bytes %= 2;
    __assume(bytes < 8);
    count += bytes;
    return count;
}

// @ 0x1014e820 forced 0,1,7,8,2,3,4,5,6
int CgiCanReturnDifference(Tuple *value, int *result)
{
    Tuple *use = Tuple::FindUse(value, 0);
    if (!use || use->opcode != 0x32)
        return 0;
    Tuple *lhs = use->src;
    unsigned char kind = lhs->next->kind;
    _ReadWriteBarrier(); // Reload the right operand after the kind check.
    if (kind != 7 || lhs->next->field_28 || lhs->next->field_2c)
        return 0;
    if (CgiAllUsesCompareWithZero(value, 0, result)) {
        _ReadWriteBarrier(); // Preserve the branch rather than negating the call result.
        return 1;
    }
    return 0;
}

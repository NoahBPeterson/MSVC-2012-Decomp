// Chooses how a block copy or fill is expanded.
#include "memory_args.h"

// Reads the kind into a register before the compare.
static __forceinline int IsKind(Tuple *t, int wanted)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind == wanted;
}

class ValidateNoWorkerWrite;
template <class T, class Validator> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
struct tagMOD {
    char field_0[0x363];
    char field_363;
};
extern __declspec(thread) tagMOD *tls_850;
extern __declspec(thread) int tls_dcf4;

unsigned __int64 CgiFindMemIntrinBlockSizeInBytes(unsigned short op, Tuple *t, Tuple **const args);
int CgiFindMemIntrinAlignmentInBytes(unsigned short op, Tuple *t, Tuple **const args);
int CgiGcpuClassifyMemBlockType(unsigned __int64 size);
int CgiGetBlockIntrinArgAlign(Tuple *operand, Tuple *constant, int limit, int promote);
int CgiGcpuMemcpyBlkMovAlignedXMMUnrollWorthIt(Tuple *t, Tuple **const args, int blockClass, unsigned __int64 size,
                                               int sourceAlign, int targetAlign);
int CgiGcpuBlkInitOrMovUnrollWorthIt(Tuple *t, Tuple **const args, int blockClass);
int CgiGcpuBlkInitOrMovToLoopWorthIt(Tuple *t, Tuple **const args, int blockClass, unsigned __int64 size, int align,
                                     int allowCall);
int CgiGcpuBlkInitOrMovToCallWorthIt(Tuple *t, Tuple **const args, int align, int allowCall);
int CgiGcpuMemcpyUnrollWorthIt(Tuple *t, Tuple **const args, int blockClass, unsigned __int64 size, int align);
int CgiGcpuMemcpyAlignedStringWorthIt(Tuple *t, Tuple **const args, int blockClass, unsigned __int64 size, int align);
int CgiGcpuMemcpyToLoopWorthIt(Tuple *t, Tuple **const args, int blockClass, unsigned __int64 size, int align,
                               int allowCall);
int CgiGcpuMemsetUnrollWorthIt(Tuple *t, Tuple **const args, int blockClass, unsigned __int64 size, int align);
int CgiGcpuMemsetAlignedStringWorthIt(Tuple *t, Tuple **const args, int blockClass, unsigned __int64 size, int align);

enum { UNROLL = 0, UNROLL_XMM = 1, STRING = 2, ALIGNED_STRING = 3, CALL = 4, LOOP = 5, FAST_CALL = 6 };

static __forceinline int XmmUnrollWorthIt(Tuple *t, Tuple **const args, int blockClass, unsigned __int64 size)
{
    Tuple *target = args[0];
    Tuple *targetAlign = args[3];
    int fromSource = CgiGetBlockIntrinArgAlign(args[1], args[4], 16, 1);
    int fromTarget = CgiGetBlockIntrinArgAlign(target, targetAlign, 16, 1);
    return CgiGcpuMemcpyBlkMovAlignedXMMUnrollWorthIt(t, args, blockClass, size, fromSource, fromTarget);
}

// @ 0x101533f0 forced 0,1,5,6,7,13,14,15,27,34,16,17,19,32,26,28,29,18,20,21,23,24,2,3,4,8,9,10,11,12,22,30,33,31,25; conv ?CgiGcpuMemcpyAlignedStringWorthIt@@YIHPAVTuple@@QAPAV1@H_KH@Z dead=0,1,2,3; conv ?CgiGcpuMemsetAlignedStringWorthIt@@YIHPAVTuple@@QAPAV1@H_KH@Z dead=0,1,2,3; conv ?CgiGcpuMemcpyToLoopWorthIt@@YIHPAVTuple@@QAPAV1@H_KHH@Z dead=0,1,3,4,5; conv ?CgiGcpuBlkInitOrMovToLoopWorthIt@@YIHPAVTuple@@QAPAV1@H_KHH@Z dead=3; conv ?CgiGcpuBlkInitOrMovToCallWorthIt@@YIHPAVTuple@@QAPAV1@HH@Z dead=2
int CgiBestBlockIntrinExpansionMethod(Tuple *t, Tuple **const args, int allowCall)
{
    unsigned short op = t->intrinsic;
    unsigned __int64 size = CgiFindMemIntrinBlockSizeInBytes(op, t, args);
    int blockClass = CgiGcpuClassifyMemBlockType(size);
    int align = CgiFindMemIntrinAlignmentInBytes(op, t, args);
    int method;
    if (allowCall)
        method = CALL;
    else if (align && IsKind(args[2], 7))
        method = ALIGNED_STRING;
    else
        method = STRING;
    switch (op) {
    case 0x96:
        if (XmmUnrollWorthIt(t, args, blockClass, size))
            return UNROLL_XMM;
        // fall through
    case 0x97:
        if (CgiGcpuBlkInitOrMovUnrollWorthIt(t, args, blockClass))
            return UNROLL;
        if (CgiGcpuBlkInitOrMovToLoopWorthIt(t, args, blockClass, size, align, allowCall))
            return LOOP;
        return CgiGcpuBlkInitOrMovToCallWorthIt(t, args, align, allowCall) ? CALL : ALIGNED_STRING;
    case 0xac:
        if (!tls_dcf4 || FWvmSafe.value)
            return STRING;
        if (XmmUnrollWorthIt(t, args, blockClass, size))
            return UNROLL_XMM;
        if (blockClass >= 1 && blockClass <= 4 && (allowCall || tls_850->field_363))
            return FAST_CALL;
        if (CgiGcpuMemcpyUnrollWorthIt(t, args, blockClass, size, align))
            return UNROLL;
        if (CgiGcpuMemcpyAlignedStringWorthIt(t, args, blockClass, size, align))
            return ALIGNED_STRING;
        if (CgiGcpuMemcpyToLoopWorthIt(t, args, blockClass, size, align, allowCall))
            return LOOP;
        return method;
    default:
        if (!tls_dcf4 || FWvmSafe.value)
            return STRING;
        if (CgiGcpuMemsetUnrollWorthIt(t, args, blockClass, size, align))
            return UNROLL;
        if (CgiGcpuMemsetAlignedStringWorthIt(t, args, blockClass, size, align))
            return ALIGNED_STRING;
        return method;
    }
}

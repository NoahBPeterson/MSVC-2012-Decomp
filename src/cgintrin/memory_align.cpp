// build: /Ob1
#include "memory_args.h"
#include "context.h"

class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled {
public:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
unsigned LoGetCorrectOprAlignment(Tuple *, unsigned, unsigned);

// @ 0x10153740 forced 0,1,2,8,3,4,5,6,7
void CgiPromoteMemIntrinOprAlignIfPossible(Tuple *operand, Tuple *constant, int limit, int *alignment)
{
    if (tlsContext.optimizing && !FWvmSafe.value && operand->kind == 3) {
        int actual = (int)(1ui64 << (unsigned char)(operand->sym->alignment - 1));
        if (actual < limit && actual > constant->value) {
            constant->value = actual;
            *alignment = actual;
        }
    }
}

// @ 0x101536c0 forced 0,1,2,5,6,7,8,9,10,12,11,4,3; speed off; reg alignment ecx
int CgiGetBlockIntrinArgAlign(Tuple *operand, Tuple *constant, int limit, int promote)
{
    int alignment;
    if (constant && constant->kind == 7) {
        __int64 value = constant->value;
        if (!value)
            value = 1;
        alignment = (int)value;
    } else
        alignment = LoGetCorrectOprAlignment(operand, limit, limit);
    if (promote && constant && constant->kind == 7 && alignment < limit)
        CgiPromoteMemIntrinOprAlignIfPossible(operand, constant, limit, &alignment);
    return alignment < limit ? alignment : limit;
}

// @ 0x10153650 forced 0,1,2,3,6,5,4; speed off; reg _args$2 eax; reg _args$1 edx
int CgiFindMemIntrinAlignmentInBytes(unsigned short op, Tuple *t, Tuple *args[])
{
    int id = op;
    if (id > 0x97) {
        if (id == 0xac) {
            Tuple *dst = args[0];
            Tuple *dstAlign = args[3];
            int source = CgiGetBlockIntrinArgAlign(args[1], args[4], 16, 1);
            int dest = CgiGetBlockIntrinArgAlign(dst, dstAlign, 16, 1);
            if (dest < source)
                return dest;
            return source;
        }
        Tuple *dst = args[0];
        Tuple *align = args[3];
        int promote = args[1]->kind == 7;
        return CgiGetBlockIntrinArgAlign(dst, align, 8, promote);
    }
    return (short)t->elementSize;
}

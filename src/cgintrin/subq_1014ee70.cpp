// The choice of an expansion for memcmp.
#include "tuple.h"
#include "accessors.h"
#include "context.h"

struct tagSYM {
    char field_0[8];
    unsigned char storage;          // +0x08
    char field_9[11];
    int lifetime;                   // +0x14
};



class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

int CgiCanIntegrateJcc(Tuple *, Tuple **, Tuple **, unsigned char *);
int CgiCanUseComparison(Tuple *, Tuple **, Tuple **, unsigned char *);
int CgiCanReturnDifference(Tuple *, int *);
unsigned __int64 CgiEstimateUnrolledCount(unsigned __int64, unsigned __int64);

CHECKED_READ(dst)
CHECKED_READ(sym)
CHECKED_READ(kind)

// Whether a leaf names a symbol; the mask stays in a local, as c2 keeps the `and`.
static __forceinline int NamesSymbol(Tuple *t)
{
    int mask = (1 << Read_kind(t)) & 6;
    if (!mask)
        return 0;
    return mask;
}

// Picks the cheapest expansion of an intrinsic memcmp: 0 none, 1 for no bytes, 2 to 4 by the number of compares.
// @ 0x1014ee70 forced 0,1,2,3,4,5,7,8,9,10,11,18,19,21,22,24,25,26,27,28,31,32,33,34,30,42,35,36,41,29,20,12,16,17,23,13,14,15,6,37/38,39,40; conv ?CgiEstimateUnrolledCount@@YI_K_K0@Z dead=1; reg t277#1 ecx; order 0 8 < 5; order 0 3 < 12 < 11 < 7 < 13
int CgiBestMemcmpExpansionMethod(Tuple *instr, Tuple **args, int width, int unaligned, int *inlined, int *use,
                                 Tuple **compare, Tuple **consumer)
{
    Tuple *length = args[2];
    unsigned char condition = 0;
    *consumer = 0;
    *compare = 0;
    *inlined = 0;
    *use = 0;
    if (!tlsContext.optimizing || FWvmSafe.value || length->kind != 7 || tlsContext.profileMode == 1)
        return 0;
    unsigned __int64 bytes = length->ival;
    // The halves are tested one after the other; `bytes == 0` would combine them with an `or`.
    if (!(unsigned)bytes && !(unsigned)(bytes >> 32))
        return 1;
    if (NamesSymbol(Read_dst(instr)) && Read_sym(Read_dst(instr))->storage == 3) {
        if (CgiCanIntegrateJcc(instr, compare, consumer, &condition)) {
            *use = condition == 2 ? 4 : 3;
            *inlined = 1;
        } else if (CgiCanUseComparison(instr, compare, consumer, &condition)) {
            *use = 2;
            *inlined = condition == 1 || condition == 2;
        } else if (CgiCanReturnDifference(instr, inlined))
            *use = 1;
    }
    if (unaligned || instr->field_4a_u8)
        *inlined = 0;
    unsigned __int64 compares;
    if (*inlined)
        compares = CgiEstimateUnrolledCount(width * bytes, 0);
    else
        compares = bytes;
    if (tlsContext.favorSpeed) {
        if (compares <= 3)
            return 2;
        if (bytes <= (unaligned ? 8u : 6u))
            return 3;
        if (unaligned && width >= 2)
            return 4;
    } else if (compares <= 3)
        return 2;
    return 0;
}

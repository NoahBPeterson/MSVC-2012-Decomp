// LurClassifyReduction: classify a reduction by its allowable unroll amounts.

#include "decls.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

int __fastcall LurDetermineReductionUnrollAmount(tagLOOP *loop, __int64 a, __int64 b, int *x, int *y, int *z,
                                                 int *variable);
void __fastcall LurReplaceShiftsByRotates(tagLOOP *loop);

// @ 0x101a0170 forced 0,1,2,3,4,5,13,14,15,6,7,12,9,8,10,11; counts entry=1000 fill @9=999 @10=1 @13=1 @14=0; speed off; reg _tag$1 eax
int __fastcall LurClassifyReduction(tagLOOP *loop, __int64 a, __int64 b, __int64 c)
{
    int x, y, z;
    int variable = 0;
    int amount = LurDetermineReductionUnrollAmount(loop, a, c, &x, &y, &z, &variable);

    LurReplaceShiftsByRotates(loop);
    int whole;                      // the count when the loop is unrolled completely, else 0
    if (amount > 0 && amount == c)
        whole = amount;
    else
        whole = variable;
    if (amount < 2) {
        LurCacheUnrollInfo(loop, (lurClassTag)20, whole, amount, c, a, b, x, y, z);
        return 0;
    }
    if (amount == 0 && a == 0)
        return 0;
    lurClassTag tag;
    if (whole) {
        _ReadWriteBarrier();        // keeps the branch: without it c2 computes 1 or 4 with neg/sbb/and/add
        tag = (lurClassTag)1;
    } else {
        tag = (lurClassTag)4;
    }
    LurCacheUnrollInfo(loop, tag, whole, amount, c, a, b, x, y, z);
    return 1;
}

// Loop classification.
#include "lur.h"

enum lurClassTag {};

// The unrolling state a loop carries in its tagLUR.
struct UnrollState {
    int field_0[5];
    int peel;                                      // 0x14
};

void __fastcall LurSimplePreprocessDo(tagLOOP *loop);
int __fastcall LurDetermineDoUnrollAmount(tagLOOP *loop, __int64 entries, __int64 averageTrips, __int64 tripCount,
                                          int *blockCount, int *tupleCount, int *floatCount, int *completeAmount);
int __fastcall LurTupleCountOfLoop(tagLOOP *loop);
void __fastcall LurReplaceShiftsByRotates(tagLOOP *loop);
int __fastcall LurDeterminePeel(tagLOOP *loop);
void __fastcall LurCacheUnrollInfo(tagLOOP *loop, lurClassTag tag, int a, int b, __int64 c, __int64 d, __int64 e, int f,
                                   int g, int h);

// @ 0x100869c0 forced 0,1,6,9,10,11,13,7,8,12,2,3,4,5; frame align pad
int __fastcall LurClassifyDo(tagLOOP *loop, __int64 averageTrips, __int64 entries, __int64 tripCount)
{
    int floats, tuples, blocks, complete;
    LurSimplePreprocessDo(loop);
    blocks = tuples = floats = complete = 0;
    int amount = LurDetermineDoUnrollAmount(loop, entries, averageTrips, tripCount, &blocks, &tuples, &floats, &complete);
    // The copies of a loop with loops inside it may have 500 tuples together.
    if (amount && loop->nested) {
        __int64 tupleCount = LurTupleCountOfLoop(loop);
        __assume(tupleCount >= 0);
        if (amount * tupleCount > 500)
            amount = 0;
    }
    LurReplaceShiftsByRotates(loop);
    int copies = amount > 0 && amount == tripCount ? amount : complete;
    if (amount < 2) {
        LurCacheUnrollInfo(loop, (lurClassTag)0x14, copies, amount, tripCount, averageTrips, entries, blocks, tuples,
                           floats);
        return 0;
    }
    LurCacheUnrollInfo(loop, (lurClassTag)1, copies, amount, tripCount, averageTrips, entries, blocks, tuples, floats);
    ((UnrollState *)loop->lur)->peel = LurDeterminePeel(loop);
    return 1;
}

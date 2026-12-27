// Unrolling a do-while loop (lur.obj).
#include "lur.h"
#include "context.h"

struct tagFUNC;

struct LurDoWhileInfo {
    char pad_0[0x10];
    int unrollAmount;
};

tagBLOCK *__fastcall LurMultiExitSingleTarget(tagLOOP *loop);
__int64 __fastcall LurFixedTripCount(tagLOOP *loop, tagLUR *lur);
int __fastcall LurCompletelyUnroll(tagLOOP *loop, __int64 trip);
void __fastcall LurCompletelyUnrollLoop(tagLOOP *loop, __int64 count);
void __fastcall LurUnrollDoFixedAmount(tagLOOP *loop, int amount, int flag);
void __fastcall LurUnrollWhileLoop(tagLOOP *loop, tagLUR *lur, tagFUNC *func);

// Testing low and high halves separately reproduces `test eax, eax / jne / test edx, edx / je`
// instead of `or eax, edx / je` after `__allrem`.
static __forceinline bool LurRemIsZero(__int64 rem)
{
    return (unsigned)rem == 0 && (unsigned)((unsigned __int64)rem >> 32) == 0;
}

// @ 0x101d3a20 exact
int __fastcall LurUnrollDoWhileLoop(tagLOOP *loop, tagFUNC *fn)
{
    tagLUR *lur = loop->lur;
    if (!lur)
        return 0;
    if (LurMultiExitSingleTarget(loop)) {
        __int64 trip = LurFixedTripCount(loop, lur);
        if (trip) {
            int complete = LurCompletelyUnroll(loop, trip);
            if (complete) {
                LurCompletelyUnrollLoop(loop, complete);
                ++tlsContext.tls_ef88;
                return 1;
            }
            int amount = ((LurDoWhileInfo *)lur)->unrollAmount;
            if (amount < 2)
                return 0;
            if (!LurRemIsZero(trip % amount)) {
                ++amount;
                while (amount > 1) {
                    if (LurRemIsZero(trip % amount))
                        break;
                    --amount;
                }
                if (amount == 1)
                    return 0;
            }
            LurUnrollDoFixedAmount(loop, amount, 0);
            return 1;
        }
    }
    if (loop->field_44) {
        LurUnrollWhileLoop(loop, lur, fn);
        return 1;
    }
    return 0;
}

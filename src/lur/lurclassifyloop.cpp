// Sorts a loop into the class that says how it may be unrolled.
#include "loop.h"
#include "block.h"
#include "symbol.h"
#include "tuple.h"
#include "context.h"
struct tagPROBEINFO;
struct tagSYMLINK { char field_0[0x10]; int field_10; };
struct tagTUPLIST { Tuple *instr; char field_4[0x10]; tagTUPLIST *next; };
enum lurClassTag { LUR_NONE, LUR_DO, LUR_2, LUR_3, LUR_4, LUR_5, LUR_C = 0xc, LUR_D, LUR_E, LUR_F, LUR_14 = 0x14 };

enum LUR_ANALYSIS_RESULT { LUR_ANALYSIS_NONE };
int FgInArcCount(tagBLOCK *);
int LurCanonicalBottomTestedWithAnalysis(tagLOOP *, Tuple *, unsigned char, LUR_ANALYSIS_RESULT *);
Tuple *LurDeriveTestFromSsa(Tuple *);
int LurLinearTest(tagLOOP *, Tuple *, __int64 *);
void LurObtainSecondaryIvs(tagLOOP *);
void LurSecondaryIvPositions(tagLOOP *);
int LurMultipleExits(tagLOOP *);
int LurReductionsPresent(tagLOOP *);
int LurNothingToRename(tagLOOP *);
// @ 0x10088700 forced 0,2,4,5,6,7,8,9,10,11,12,14,15,19,16,18,1,17,13,3
lurClassTag LurClassifyLoop(tagLOOP *loop, __int64 *step)
{
    *step = 0;
    if (loop->flags_int & 1)
        return LUR_C;
    if (loop->flags_int & 4)
        return LUR_D;
    if (FgInArcCount(loop->head) == 2) {
        if (loop->flags_int & 2) {
            Tuple *branch = loop->tail->last->prev;
            LUR_ANALYSIS_RESULT result;
            if (LurCanonicalBottomTestedWithAnalysis(loop, branch, 1, &result)) {
                Tuple *test = LurDeriveTestFromSsa(branch);
                if (test && branch->prev == test && LurLinearTest(loop, test, step)) {
                    LurObtainSecondaryIvs(loop);
                    LurSecondaryIvPositions(loop);
                    if (!LurMultipleExits(loop) && tlsContext.tls_ef98 && LurReductionsPresent(loop))
                        return LUR_4;
                    return LUR_DO;
                }
            }
            LurObtainSecondaryIvs(loop);
            LurSecondaryIvPositions(loop);
            return LurNothingToRename(loop) ? LUR_5 : LUR_2;
        }
        return LUR_F;
    }
    return LUR_E;
}

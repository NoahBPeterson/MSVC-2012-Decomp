// Vectorises a loop once it is decided on: statement by statement, after what prepares its scalars.
#include "statements_b163.h"

void __fastcall sub_10175ab0(tagFUNC *func, Tuple *loop);
void __fastcall sub_10175970(tagFUNC *func, Tuple *loop, int width, ISA_AVAILABILITY isa);
void __fastcall sub_10175a20(Tuple *loop);
void __fastcall sub_101eab50(Tuple *loop, int width);
void VECT_ScalarPromote_AfterCommit(tagFUNC *func, Tuple *loop, int width, ISA_AVAILABILITY isa);
void VECT_ScalarExpand(Tuple *loop, int width, ISA_AVAILABILITY isa);
void VECT_GenSIMDInstructions(Tuple *loop, tagBLOCK *stmt, int width, ISA_AVAILABILITY isa);

// @ 0x10173f50 forced 0,1,3,4,5,7,2/6; frame align pad; speed off; conv ?VECT_ScalarPromote_AfterCommit@@YIXPAUtagFUNC@@PAVTuple@@HW4ISA_AVAILABILITY@@@Z dead=0,3; conv ?sub_10175970@@YIXPAUtagFUNC@@PAVTuple@@HW4ISA_AVAILABILITY@@@Z dead=0,3; conv ?VECT_ScalarExpand@@YIXPAVTuple@@HW4ISA_AVAILABILITY@@@Z dead=2; conv ?VECT_GenSIMDInstructions@@YIXPAVTuple@@PAUtagBLOCK@@HW4ISA_AVAILABILITY@@@Z dead=3
void __fastcall sub_10173f50(tagFUNC *func, Tuple *loop, int width, ISA_AVAILABILITY isa)
{
    sub_10175ab0(func, loop);
    sub_10175970(func, loop, width, isa);
    sub_10175a20(loop);
    VECT_ScalarPromote_AfterCommit(func, loop, width, isa);
    VECT_ScalarExpand(loop, width, isa);
    tagBLOCK *end = BlockOf(LoopOf(loop)->exit);
    for (tagBLOCK *stmt = BlockOf(LoopOf(loop)->body); stmt != end; stmt = NextStatementChecked(stmt)) {
        VECT_GenSIMDInstructions(loop, stmt, width, isa);
        LoopOf(loop)->field_b1 = true;
    }
    if (LoopOf(loop)->field_e0)
        sub_101eab50(loop, width);
}

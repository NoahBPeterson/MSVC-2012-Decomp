// Scalar reductions: generates the code for each sum of a loop.
#include "statements_b163.h"

bool VECT_IsAddressInstruction(Tuple *);
void VECT_GenerateScalarReductionCode(Tuple *loop, Tuple *t, Tuple *, Tuple *, Tuple *, int width, ISA_AVAILABILITY isa);
bool __fastcall sub_10176f40(Tuple *t, Tuple *loop, Tuple **outer, Tuple **inner, Tuple **sum);

// @ 0x10175970 forced 0,1,4,10,11,5,6,7,8,13,2,3~,14,15,16,9,12; counts entry=1000 bi@21.0=0:0:0 fill; speed off; frame align pad; conv ?VECT_GenerateScalarReductionCode@@YIXPAVTuple@@0000HW4ISA_AVAILABILITY@@@Z dead=6; reg _t$1 edi; reg _stmt$1 esi
void __fastcall sub_10175970(tagFUNC *func, Tuple *loop, int width, ISA_AVAILABILITY isa)
{
    tagBLOCK *end = BlockOf(LoopOf(loop)->exit);
    for (tagBLOCK *stmt = BlockOf(LoopOf(loop)->body); stmt != end; stmt = NextStatement(stmt)) {
        for (Tuple *t = stmt->first->next; t != stmt->last; t = t->next) {
            if ((t->flags & TUPLE_IS_INSTR) && !VECT_IsAddressInstruction(t) && t->opcode == 0x529) {
                Tuple *outer, *inner, *sum;
                if (sub_10176f40(t, loop, &outer, &inner, &sum))
                    VECT_GenerateScalarReductionCode(loop, t, outer, inner, sum, width, isa);
            }
        }
    }
}

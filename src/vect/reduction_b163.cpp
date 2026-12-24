// Scalar reductions: generates the code for each sum of a loop.
#include "statements_b163.h"

bool VECT_IsAddressInstruction(Tuple *);
void VECT_GenerateScalarReductionCode(Tuple *loop, Tuple *t, Tuple *, Tuple *, Tuple *, int width, ISA_AVAILABILITY isa);
bool __fastcall sub_10176f40(Tuple *t, Tuple *loop, Tuple **outer, Tuple **inner, Tuple **sum);

// @ 0x10175970 open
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

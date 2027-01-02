// Test the source operands of a tuple, as used by fixuplifetime.cpp.
#include "ncollifetime.h"
#include "symbol.h"
#include "tuple.h"
#include "context.h"


struct tagNCOLREGION;

// A register source without a physical register is uncolored if its home
// symbol's lifetime has no regions. The caller decides whether bit 0x80 counts.
// @ 0x100ca350 forced 0,7,8,1,6,10,11,2,3,4,5,9
int __fastcall NColCheckForUncolored(unsigned position, int includeFlagged)
{
    for (Tuple *src = tlsContext.tuples[position]->src; src; src = src->next) {
        if (src->kind != KIND_REG || src->reg)
            continue;
        if ((src->operandFlags & 0x80) && !includeFlagged)
            continue;
        unsigned index = src->sym->home->candidate;
        if (!tlsContext.candidates[index].regions)
            return 1;
    }
    return 0;
}

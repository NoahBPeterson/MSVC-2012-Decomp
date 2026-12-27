// Simple intrinsic expansions that build one instruction and return it.
#include "fleet/decls_s032.h"
#include "context.h"

// @ 0x1024c3b0 forced frame align pad
void CgiMMIntrinFMA3Reorder(Tuple *instr)
{
    Tuple *dst = instr->src;
    Tuple *mid = dst->next;
    Tuple *leaf = mid->next;
    if (((1 << leaf->kind) & 0x60) != 0)
        return;
    if (((1 << dst->kind) & 0x60) != 0 && ((1 << mid->kind) & 0x60) == 0)
        Tuple::SwapSrcs(instr);
    MscMoveFMA3Src3(instr, 0);
}

// An integer constant (kind 7).
struct IntConstTuple {
    char field_0[0x28];
    __int64 value;
};

// Adding the constant 1 is passed on as an increment, without an amount.
// @ 0x10248d80 forced reg amount esi
Tuple *CgiAddGS(Tuple *instr, Tuple **args)
{
    Tuple *amount = args[1];
    Tuple *add = amount->kind == 7 && ((IntConstTuple *)amount)->value == 1 ? 0 : amount;
    return CgiIncAddGS(instr, args[0], add, amount->type);
}

// @ 0x1024a2e0 exact
Tuple *CgiExpandXend(Tuple *instr, Tuple **args)
{
    Tuple *t = Tuple::MakeInstr(0x4f3, *(TupleType *)&g_103fa5ec, Tuple::InsertBefore, instr);
    if (tlsContext.optimizing != 0 && FWvmSafe.value == 0) {
        Tuple::AppendSrc(t, Tuple::MakeSymSet(1));
        Tuple::AppendDst(t, Tuple::MakeSymSet(1));
    }
    return t;
}

// @ 0x1024a170 exact
Tuple *CgiExpandXabort(Tuple *instr, Tuple **args)
{
    Tuple *t = Tuple::MakeUnaryNoDst(0x4f2, args[0]->type, args[0], Tuple::InsertBefore, instr);
    if (tlsContext.optimizing != 0 && FWvmSafe.value == 0) {
        Tuple::AppendSrc(t, Tuple::MakeSymSet(1));
        Tuple::AppendDst(t, Tuple::MakeSymSet(1));
    }
    return t;
}

// Intrinsics that expand into instructions carrying a set of memory locations (PAS).
#include "tuple.h"
#include "context.h"
#include "accesscontrolled.h"

extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern TupleType g_103fa5ec;

// @ 0x101b4470 forced 0,3,4/1,2; frame align pad
Tuple *CgiReadWriteBarrier(Tuple *instr)
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    if (state->optimizing && !FWvmSafe.value) {
        Tuple *t = Tuple::MakeExcept(0x577, g_103fa5ec);
        Tuple::AppendSrc(t, instr->src);
        Tuple::AppendDst(t, instr->dst);
        Tuple::InsertAfter(instr, t);
        return t;
    }
    return instr->next;
}

// @ 0x1024dfa0 exact
Tuple *CgiReadBarrier(Tuple *instr)
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    if (state->optimizing && !FWvmSafe.value) {
        Tuple *opr = instr->dst;
        Tuple *t = Tuple::MakeExcept(0x577, g_103fa5ec);
        Tuple::AppendDst(t, opr);
        Tuple::InsertAfter(instr, t);
        return t;
    }
    return instr->next;
}

// @ 0x1024fcb0 forced frame align pad
Tuple *CgiWriteBarrier(Tuple *instr)
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    if (state->optimizing && !FWvmSafe.value) {
        Tuple *t = Tuple::MakeExcept(0x577, g_103fa5ec);
        Tuple::AppendSrc(t, instr->src);
        Tuple::InsertAfter(instr, t);
        return t;
    }
    return instr->next;
}

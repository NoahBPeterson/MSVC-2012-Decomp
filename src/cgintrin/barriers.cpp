// Intrinsics that expand into instructions carrying a set of memory locations (PAS).
#include "tuple.h"

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled {
public:
    T value;
    __forceinline operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern TupleType g_103fa5ec;

// The thread's state from offset 8 on. Reached through its address, which the assumption keeps in a register of its own
// (docs/codegen.md, "Thread-local state").
struct ThreadState {
    char pad_0[0xdcec];
    int field_dcec;                                 // 0xdcf4 of the thread's block
};
extern __declspec(thread) ThreadState tls_8;

// @ 0x101b4470 forced 0,3,4/1,2; frame align pad
Tuple *CgiReadWriteBarrier(Tuple *instr)
{
    ThreadState *state = &tls_8;
    __assume(state != 0);
    if (state->field_dcec && !FWvmSafe) {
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
    ThreadState *state = &tls_8;
    __assume(state != 0);
    if (state->field_dcec && !FWvmSafe) {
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
    ThreadState *state = &tls_8;
    __assume(state != 0);
    if (state->field_dcec && !FWvmSafe) {
        Tuple *t = Tuple::MakeExcept(0x577, g_103fa5ec);
        Tuple::AppendSrc(t, instr->src);
        Tuple::InsertAfter(instr, t);
        return t;
    }
    return instr->next;
}

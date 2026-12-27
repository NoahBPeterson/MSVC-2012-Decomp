// Instruction construction with an "insert before" callback, lowerw.obj.
#include "tuple.h"
#include "context.h"

typedef void (__fastcall *InsertFn)(Tuple *, Tuple *);

// @ 0x10183350 exact
Tuple *__fastcall WvmMakeInstr(unsigned long op, TupleType ty)
{
    // Materialising the state pointer (the thread's block + 8) keeps the separate add eax, 8.
    CContext *state = &tlsContext;
    return Tuple::MakeInstr(op, ty, Tuple::InsertBefore, state->insertPlace);
}

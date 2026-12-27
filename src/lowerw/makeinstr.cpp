// Instruction construction with an "insert before" callback, lowerw.obj.
#include "tuple.h"

extern __declspec(thread) unsigned char tls_0[0x13000];
typedef void (__fastcall *InsertFn)(Tuple *, Tuple *);

// @ 0x10183350 exact
Tuple *__fastcall WvmMakeInstr(unsigned long op, TupleType ty)
{
    // Materialising the state pointer (tls_0 + 8) keeps the separate add eax, 8.
    unsigned char *state = tls_0 + 8;
    return Tuple::MakeInstr(op, ty, Tuple::InsertBefore, *(Tuple **)(state + 0x12430));
}

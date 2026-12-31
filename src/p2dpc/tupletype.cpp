// TupleType helpers from p2dpc.obj.
#include "tuple.h"
#include "fleet/p2dpc_s018.h"

// TupleType is a class with non-trivial copy, which is why passing it by value uses the
// push/mov [esp]/call sequence rather than a direct push.


// @ 0x10237920 exact
int __fastcall DPCCodeEmitter::UseDwordType(Tuple *t)
{
    TupleType tt = t->type;
    return UseDwordType(tt);
}

int __fastcall DPCCodeEmitter::UseDwordType(TupleType tt) { return tt.bits; }

// gz.obj: record an uninitialised definition for the runtime check.
#include "symbol.h"
#include "tuple.h"
#include "context.h"




extern TupleType g_103e79c4;

static __forceinline Tuple *FlagVar(int idx)
{
    CContext *state = &tlsContext;
    __assume(state != 0);  // true of any address; keeps the original's `add eax, 8`
    return state->flagVars[idx];
}

// @ 0x101c99e0 forced reg _state$1 eax; reg t168 eax; reg _idx$1 edi; reg t167 eax
void __fastcall RtcUninitDef(Tuple *t, int idx, tagSYM *)
{
    Tuple::MakeUnary(0x510, g_103e79c4, FlagVar(idx), Tuple::MakeIntConst(g_103e79c4, 1), Tuple::InsertBefore, t);
}

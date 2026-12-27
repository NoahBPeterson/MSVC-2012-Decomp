// gz.obj: record an uninitialised definition for the runtime check.
#include "context.h"

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &o) : bits(o.bits) {}
};

class Tuple {
public:
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
};

struct tagSYM {};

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

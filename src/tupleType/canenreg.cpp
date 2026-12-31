// tupleType.obj: whether a TupleType can stay in a register.
// build: ltcg
#include "tuple.h"


extern const int g_10002820[42];            // per-index enregistration results
unsigned char __fastcall TyMdCanEnReg(TupleType type);

// A stand-in for CanEnreg's sake with the callee's meaning, not the original's code (548 bytes; the real
// GetIndex is in subq_100e0460.cpp). What matters is that it keeps `this` (ecx) alive, as the whole-program
// build knows the real one does, so the caller can read the type word through it after the call.
__declspec(noinline) int TupleType::GetIndex() const
{
    return bits;
}

// A stand-in for CanEnreg's sake with the callee's meaning, not the original's code (84 bytes; the real one is
// in src/mdmisc/tymdcanenreg.cpp). It reads the type word only, and leaves esi alone.
__declspec(noinline) unsigned char __fastcall TyMdCanEnReg(TupleType type)
{
    TupleType *p = &type;
    return (unsigned char)(p->bits & 1);
}

// Whether the type can live in a register: the type module decides, and otherwise a per-index table does.
// @ 0x1015a8f0 exact
int TupleType::CanEnreg() const
{
    int index = GetIndex();
    if (TyMdCanEnReg(*this) == 1)
        return 1;
    return g_10002820[index];
}

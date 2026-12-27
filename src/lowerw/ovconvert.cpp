// build: ltcg
// Overflow instruction conversion in the MSIL lowering pass.
#include "typemap.h"

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    int GetIndex() const;
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind, flags, field_e, condition;
    TupleType type;
    char pad_14[0x1c];
    Tuple *src;
};

Tuple * __fastcall WvmMakeInstr(unsigned long opcode, TupleType type);
extern TypeMap<unsigned long> g_103f9db8, g_103f9e60;

// GetIndex does not touch ECX; the whole-program link lets callers keep their `this` there across it.
__declspec(noinline) int TupleType::GetIndex() const
{
    return (bits >> 12) & 0x1f;
}

// @ 0x101f33f0 exact
void __fastcall WvmLoOvConvert(Tuple *t)
{
    unsigned long opcode;
    if ((t->src->type.bits & 0x1f000) != 0x2000)
        opcode = g_103f9db8[t->type.GetIndex()];
    else
        opcode = g_103f9e60[t->type.GetIndex()];
    WvmMakeInstr(opcode, t->type);
}

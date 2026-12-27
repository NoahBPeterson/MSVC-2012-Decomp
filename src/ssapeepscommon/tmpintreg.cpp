// Scratch integer-register allocation for peephole rewrites.
#include "tuple.h"
#include "context.h"

struct tagSYM {
    char pad_0[0x64];
};
extern TupleType g_103fa2dc;

int __fastcall PpSsaOperandTupleIsLive(Tuple *, Tuple *);

// @ 0x100e7220 forced 0,1,2,3,5,4
Tuple *__fastcall PpSsaAllocateTmpIntReg(Tuple *t)
{
    Tuple *r = Tuple::MakePhysReg(1, g_103fa2dc);
    for (unsigned i = 1; i <= 16; ++i) {
        tagSYM *p = &tlsContext.registers[i];
        r->sym = p;
        r->reg = p;
        if (!PpSsaOperandTupleIsLive(t, r))
            return r;
    }
    Tuple::Free(r);
    return 0;
}

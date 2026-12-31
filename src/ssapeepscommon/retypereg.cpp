// Give a register tuple its new type, rebuilding the physical register if needed.
#include "symbol.h"
#include "tuple.h"
#include "context.h"


tagSYM *RegGetSubReg(tagSYM *, int, int);
Tuple *SzoRetypeLeaf(Tuple *, TupleType, int);

// @ 0x1008e190 forced 0,1,3,2; reg t ebx; reg sym edi
void PpSsaRetypeReg(Tuple *t, TupleType newtype)
{
    if (!t)
        return;
    if (((unsigned short)t->type.bits ^ (unsigned short)newtype.bits) & 0xfff) {
        unsigned bits = newtype.bits;
        int number = t->reg->home->number_int;
        CContext *state = &tlsContext;
        __assume(state != 0);
        tagSYM *sym = &state->registers[number];
        t->reg = RegGetSubReg(sym, (bits & 0xfff) << 3, 0);
        TupleType nt;
        nt.bits = bits;
        SzoRetypeLeaf(t, nt, 0);
    }
}

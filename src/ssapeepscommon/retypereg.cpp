// Give a register tuple its new type, rebuilding the physical register if needed.
#include "tuple.h"
#include "context.h"

struct tagSYM {
    char field_0[0xc];
    tagSYM *home;
    char field_10[0x10];
    int number;                         // 0x20
    char field_24[0x40];                // 0x64 bytes per register-table entry
};

tagSYM *RegGetSubReg(tagSYM *, int, int);
Tuple *SzoRetypeLeaf(Tuple *, TupleType, int);

// @ 0x1008e190 forced 0,1,3,2; reg t ebx; reg sym edi
void PpSsaRetypeReg(Tuple *t, TupleType newtype)
{
    if (!t)
        return;
    if (((unsigned short)t->type.bits ^ (unsigned short)newtype.bits) & 0xfff) {
        unsigned bits = newtype.bits;
        int number = t->reg->home->number;
        CContext *state = &tlsContext;
        __assume(state != 0);
        tagSYM *sym = &state->registers[number];
        t->reg = RegGetSubReg(sym, (bits & 0xfff) << 3, 0);
        TupleType nt;
        nt.bits = bits;
        SzoRetypeLeaf(t, nt, 0);
    }
}

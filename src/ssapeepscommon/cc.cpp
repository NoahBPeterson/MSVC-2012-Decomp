#include "tuple.h"


extern TupleType g_103fa2d8;
unsigned __fastcall SsaAddForwardEdge();

// @ 0x1008ee60 forced frame align pad
void __fastcall PpAddCcDst(Tuple *inst)
{
    TupleType type = *(TupleType *)&g_103fa2d8.bits;
    Tuple *reg = Tuple::MakePhysReg(0x161, type);
    Tuple *dst = Tuple::AppendDst(inst, reg);
    unsigned edge = SsaAddForwardEdge();
    dst->set_ssa_DefNo(edge);
    dst->field_14 = (dst->field_14 & ~1u) | 2;
    dst->ud_link = inst;
}

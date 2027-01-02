// Retyping an instruction and its operands during optimisation.
#include "tuple.h"

// The field_24 of the destination instruction is a pointer to a symbol whose
// base type is stored at +0 and whose low 12 type bits are stored at +0x24.
struct OptSym {
    TupleType type;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    unsigned low_type;
};

// @ 0x101de1a0 exact
void __fastcall OptRetypeOp(Tuple *instr, TupleType type)
{
    instr->type = type;
    instr = instr->dst;
    instr->type = type;
    OptSym *sym = (OptSym *)instr->field_24;
    sym->type = type;
    sym->low_type = type.bits & 0xfff;
}

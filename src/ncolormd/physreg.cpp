// Machine-dependent helpers for putting physical registers in the instruction stream.
#include "internal.h"

// @ 0x10222b80 exact
int NColMdSpecialRegBenefit(Tuple *instr, tagSYM *sym)
{
    Tuple *s = instr->src;
    if (!s || s->kind != KIND_REG)
        return 0;
    tagSYM *owner = (tagSYM *)s->field_24;
    if (owner->root != sym)
        return 0;
    switch (instr->opcode) {
    case 3: case 0xa: case 0x32: case 0x16d: case 0x29e: case 0x2a4: case 0x2b5:
        return NColInstrContainsImmed(instr, s) != 0;
    }
    return 0;
}
